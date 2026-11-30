#include "video_processing/gstreamer/blocks/components/sources/rtsp_universal_src.hpp"

#include "video_processing/gstreamer/element_linker.hpp"
#include "video_processing/gstreamer/element_factory.hpp"
#include "video_processing/gstreamer/gst_pipeline.hpp"

#include <nct_core/log.hpp>
#include <fmt/format.h>
#include <boost/algorithm/string.hpp>

namespace nct::gstreamer {

constexpr std::string_view LOG_TAG = "RtspUriSrc";
const auto TARGET_FPS = EnvProvider::get("VPA_SOURCE_FPS", 5.0f);
const auto RESET_SOURCE = EnvProvider::get("VPA_RESET_SOURCE", "NO");
const auto IS_DECLARATIVE_FPS_ENABLED = EnvProvider::get("VPA_IS_DECLARATIVE_FPS_ENABLED", "YES");

static bool is_declarative_fps_enabled() {
  return boost::algorithm::to_lower_copy(IS_DECLARATIVE_FPS_ENABLED) == "yes";
}

static GstPadProbeReturn gst_pad_probe_fps_filter(GstPad *pad_ptr, GstPadProbeInfo *info, void *data) {
  auto filter = static_cast<StreamFPSFilter *>(data);
  auto buffer = gst_pad_probe_info_get_buffer(info);

  if (filter->should_pass_pts(buffer->pts)) {
    filter->set_next_pts_from_current(buffer->pts);
    return GST_PAD_PROBE_OK;
  }

  return GST_PAD_PROBE_DROP;
}

static GstPadProbeReturn gst_pad_probe_source_callback(GstPad *pad_ptr, GstPadProbeInfo *info, void *data) {
  const UUID *camera_uuid = static_cast<UUID *>(data);
  const auto event = gst_pad_probe_info_get_event(info);

  if (event->type == GST_EVENT_EOS) {
    Log::info(LOG_TAG, fmt::format("End Of Stream (EOS) reached on stream {}", *camera_uuid));
  }

  return GST_PAD_PROBE_OK;
}

auto get_queue_leaky_type() {
  const auto &app_mode = adm::Context::get_instance().app_mode_provider.get_app_mode();

  if (app_mode == adm::AppMode::ONLINE) {
    return QueueLeakyType::Downstream;
  }
  return QueueLeakyType::None;
}

RtspURIDecodeSrc::RtspURIDecodeSrc(const UUID &stream_uuid, const StreamSettings &stream_settings)
    : SimpleBinElement(ElementNameFactory::create("RtspUriSrc")),
      camera_uuid_(stream_uuid),
      stream_settings_(stream_settings),
      fps_filter_(TARGET_FPS),
      queue_(ElementNameFactory::create("source_queue"), 1, get_queue_leaky_type()) {
  SimpleBinElement::add_child_element(queue_);

  queue_sink_pad_ = queue_.get_sink_pad();
  if (is_declarative_fps_enabled()) {
    fps_filter_probe_id_ = gst_pad_add_probe(queue_sink_pad_->get_gst_pad_ptr(), GST_PAD_PROBE_TYPE_BUFFER,
                                             gst_pad_probe_fps_filter, static_cast<void *>(&fps_filter_), nullptr);
  }

  source_pad_ = SimpleBinElement::add_ghost_pad(*queue_.get_source_pad(), PAD_NAME_DEFAULT_SOURCE);
  source_pad_probe_id_ = gst_pad_add_probe(source_pad_->get_gst_pad_ptr(), GST_PAD_PROBE_TYPE_EVENT_DOWNSTREAM,
                                           gst_pad_probe_source_callback, static_cast<void *>(&camera_uuid_), nullptr);

  create_src_element();
}

std::shared_ptr<IPad> RtspURIDecodeSrc::get_source_pad() const { return source_pad_; }

void RtspURIDecodeSrc::add_to_pipeline(IBinElement &pipeline_bin) { pipeline_bin.add_child_element(*element_ptr); }

void RtspURIDecodeSrc::remove_from_pipeline(IBinElement &pipeline_bin) {
  pipeline_bin.remove_child_element(*element_ptr);
}

void RtspURIDecodeSrc::reset() {
  if (boost::algorithm::to_lower_copy(RESET_SOURCE) == "yes") {
    Log::info(LOG_TAG, fmt::format("Resetting source -> {}", camera_uuid_));

    nvurisrcbin_->stop();
    SimpleBinElement::remove_child_element(*nvurisrcbin_);
    create_src_element();

    nvurisrcbin_->start();
  }
}

void RtspURIDecodeSrc::create_src_element() {
  Log::debug(LOG_TAG, fmt::format("Creating new src element"));
  nvurisrcbin_ = std::make_unique<Nvurisrcbin>(camera_uuid_, stream_settings_);
  SimpleBinElement::add_child_element(*nvurisrcbin_);

  nvurisrcbin_->on_pad_added_callback([this](IElement &_, IPad &new_pad) { on_src_element_pad_available(new_pad); });
}

void RtspURIDecodeSrc::on_src_element_pad_available(IPad &new_pad) {
  Log::info(LOG_TAG, fmt::format("Pad added callback: [pad name: {}]", new_pad.get_name()));

  if (!new_pad.is_video_pad()) {
    Log::info(LOG_TAG, fmt::format("Skipping new pad: [{}] - not a video.", new_pad.get_name()));
    return;
  }

  if (queue_sink_pad_->is_linked()) {
    Log::info(LOG_TAG, fmt::format("Skipping new pad: [{}] - VideoPrepSinkPad is already linked.", new_pad.get_name()));
    return;
  }

  ElementLinker::link(new_pad, *queue_sink_pad_);
}

RtspURIDecodeSrc::~RtspURIDecodeSrc() {
  if (is_declarative_fps_enabled()) {
    gst_pad_remove_probe(queue_sink_pad_->get_gst_pad_ptr(), fps_filter_probe_id_);
  }
  gst_pad_remove_probe(source_pad_->get_gst_pad_ptr(), source_pad_probe_id_);
}
}