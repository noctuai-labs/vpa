#include "video_processing/gstreamer/blocks/components/sources/nvstreammux.hpp"
#include "video_processing/gstreamer/element_linker.hpp"

#include <nct_core/pipeline/pipeline.hpp>
#include <nct_core/log.hpp>
#include <nct_core/utils/env.hpp>
#include <nct_communication/broker.hpp>

#include <nct_administration/context.hpp>
#include <fmt/format.h>
#include <numeric>

#include "gstnvdsmeta.h"
#include "nvdsmeta.h"
#include <nvbufsurface.h>

namespace nct::gstreamer {

using namespace communication;

namespace {
constexpr std::string_view LOG_TAG = "StreamMux";
const auto BUFFER_POOL_SIZE = EnvProvider::get("VPA_MUXER_BUFFER_POOL_SIZE", 20);
const auto BUFFER_MAX_LATENCY_MS = EnvProvider::get("VPA_MUXER_BUFFER_MAX_LATENCY_MS", 300);
const auto BUFFER_PUSH_TIMEOUT_MS = EnvProvider::get("VPA_MUXER_PUSH_TIMEOUT_MS", 30);
const Resolution PROCESSING_RESOLUTION(EnvProvider::get("VPA_PROCESSING_RESOLUTION", "1920x1080"));
}

static GstPadProbeReturn gst_pad_probe_valid_buffer(GstPad *pad_ptr, GstPadProbeInfo *info, void *data) {
  auto buffer = gst_pad_probe_info_get_buffer(info);

  GstMapInfo buffer_map_info{};
  memset(static_cast<void *>(&buffer_map_info), 0, sizeof(GstMapInfo));
  auto nvds_batch_meta = gst_buffer_get_nvds_batch_meta(buffer);

  gst_buffer_map(buffer, &buffer_map_info, GST_MAP_READ);
  auto nv_buf_surface = reinterpret_cast<NvBufSurface *>(buffer_map_info.data);

  if (nvds_batch_meta == nullptr) {
    Log::error(LOG_TAG, "Dropping buffer - does not contain nvds batch meta");
    return GST_PAD_PROBE_DROP;
  }

  if (nvds_batch_meta->num_frames_in_batch != nv_buf_surface->numFilled) {
    Log::error(LOG_TAG, "Dropping buffer - detected invalid buffer content- batch size does not match.");
    return GST_PAD_PROBE_DROP;
  }

  if (nvds_batch_meta->num_frames_in_batch == 0) {
    Log::error(LOG_TAG, "Dropping buffer - detected invalid buffer content - empty batch.");
    return GST_PAD_PROBE_DROP;
  }

  return GST_PAD_PROBE_OK;
}

Nvstreammux::Nvstreammux(const StreamMuxerConfig &config, const std::string &name)
    : SimpleElement(FACTORY_NAME_NVSTREAMMUX, name) {
  g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "attach-sys-ts", false, nullptr);
  g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "buffer-pool-size", BUFFER_POOL_SIZE, nullptr);
  g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "height", PROCESSING_RESOLUTION.height, "width",
               PROCESSING_RESOLUTION.width, nullptr);
  g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "max-latency", BUFFER_MAX_LATENCY_MS * 1000 * 1000,
               "batched-push-timeout", BUFFER_PUSH_TIMEOUT_MS * 1000, nullptr);
  g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "nvbuf-memory-type", 2, nullptr);  // 2 means cuda-device

  const auto &app_mode_provider = adm::Context::get_instance().app_mode_provider;
  const auto live_source = app_mode_provider.get_app_mode() == adm::AppMode::ONLINE;
  const auto batch_size = live_source ? config.batch_size : 1;

  g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "live-source", live_source, nullptr);
  g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "batch-size", batch_size, nullptr);

  source_pad = element_ptr->get_static_pad(PAD_NAME_DEFAULT_SOURCE);

  valid_buffer_probe_id_ = gst_pad_add_probe(source_pad->get_gst_pad_ptr(), GST_PAD_PROBE_TYPE_BUFFER,
                                             gst_pad_probe_valid_buffer, nullptr, nullptr);
}

Nvstreammux::~Nvstreammux() { gst_pad_remove_probe(source_pad->get_gst_pad_ptr(), valid_buffer_probe_id_); }

std::shared_ptr<IPad> Nvstreammux::get_source_pad() const { return source_pad; }

void Nvstreammux::add_source(UUID source_id, std::shared_ptr<ISource> source) {
  Log::info(LOG_TAG, fmt::format("Adding source to muxer [id: {}]", source_id));

  auto lg = std::lock_guard(mutex);

  auto source_index = next_source_id_++;
  Log::info(LOG_TAG, fmt::format("Adding source to muxer [id: {}, gst_idx: {}]", source_id, source_index));

  auto sink_pad_name = PAD_PREFIX_SINK + std::to_string(source_index);
  auto sink_pad = element_ptr->get_request_pad(sink_pad_name);

  ElementLinker::link(*source->get_source_pad(), *sink_pad);

  connected_sources.emplace(
      std::make_pair(source_id, ConnectedSource{std::move(source), std::move(sink_pad), source_index}));

  AppBroker::get_instance().publish(SourceStatus{source_id, source_index, SourceState::Added});
}

void Nvstreammux::remove_source(const UUID &source_id) {
  Log::info(LOG_TAG, fmt::format("Removing source from muxer [id: {}]", source_id));
  auto lg = std::lock_guard(mutex);

  auto connected_sources_it = connected_sources.find(source_id);

  if (connected_sources_it == connected_sources.end()) {
    Log::warn(LOG_TAG, fmt::format("Source [id: {}] was already deleted. Skipping.", source_id));
    return;
  }

  auto &connected_source = connected_sources_it->second;

  auto sink_pad = connected_source.sink_pad;

  try {
    ElementLinker::unlink(*connected_source.source->get_source_pad(), *sink_pad);

    gst_element_release_request_pad(element_ptr->get_gst_element_ptr(), connected_source.sink_pad->get_gst_pad_ptr());
  } catch (...) {
    Log::error(LOG_TAG,
               "Internal gstreamer error during pad unlinking. Gracefully putting down unstable application...");
    abort();
  }

  connected_sources.erase(connected_sources_it);

  AppBroker::get_instance().publish(SourceStatus{source_id, connected_source.source_index, SourceState::Removed});
}

void Nvstreammux::reset_source(const UUID &source_id) {
  Log::info(LOG_TAG, fmt::format("Resetting source in muxer [id: {}]", source_id));
  auto lg = std::lock_guard(mutex);

  auto connected_sources_it = connected_sources.find(source_id);

  if (connected_sources_it == connected_sources.end()) {
    Log::warn(LOG_TAG, fmt::format("Source [id: {}] was already deleted. Skipping.", source_id));
    return;
  }

  const auto &connected_source = connected_sources_it->second;
  AppBroker::get_instance().publish(SourceStatus{source_id, connected_source.source_index, SourceState::Reset});
}

}