#include "video_processing/gstreamer/gst_pipeline.hpp"
#include "video_processing/gstreamer/element_linker.hpp"

#include <nct_deepstream/batch_buffer.hpp>
#include <nct_administration/context.hpp>
#include <nct_administration/pipeline_monitor.hpp>

#include <nct_core/log.hpp>
#include <fmt/format.h>
#include <magic_enum.hpp>

namespace nct::gstreamer {

namespace {
constexpr std::string_view LOG_TAG = "GstPipeline";
constexpr std::string_view pipeline_name = "nct-pipeline";
}

void AnalyticsProcessingStartProbeCallback::operator()(GstBuffer *buffer) {
  auto batch_buffer = DeepstreamBatchBuffer(buffer);
  batch_buffer.set_creation_timestamp();
}

void CombinedProbeCallback::operator()(GstBuffer *buffer) {
  int i = 0;

  try {
    auto batch_buffer = DeepstreamBatchBuffer(buffer);
    for (auto &probe : probes_) {
      Log::trace(LOG_TAG, fmt::format("Calling probe: {}/{}", ++i, probes_.size()));
      try {
        probe(batch_buffer);
      } catch (NoctuaiError &error) {
        Log::error(LOG_TAG, fmt::format("Failed to execute result probe, no: {}, what: {}", i, error.what()));
      }
    }
  } catch (...) {
    Log::error(LOG_TAG, "Could not call the result probe. Got unknown error.");
  }
}

void CombinedProbeCallback::add_partial(const ResultProbe &probe) { probes_.push_back(probe); }

static bool bus_callback(GstBus *bus, GstMessage *message, void *data);

Pipeline::Pipeline(const PipelineSettings &settings)
    : adm_context_(adm::Context::get_instance()),
      pipeline_settings_(settings),
      dispatcher_(std::make_unique<bus::EventDispatcher>()) {
  if (adm_context_.app_mode_provider.get_app_mode() == adm::AppMode::OFFLINE) {
    add_bus_listener(std::string(pipeline_name), std::make_shared<bus::OfflineModeEventListener>());
  }

  sources_block_ = std::make_unique<SourceBlock>(settings.processing);
  analytics_block_ = std::make_unique<AnalyticsBlock>(settings.processing);
  sink_block_ = SinkBlockFactory::create(settings);

  build();

  analytics_output_probe_pad_ = analytics_block_->get_source_pad();
  analytics_output_probe_callback_ = std::make_shared<CombinedProbeCallback>();
  metadata_output_probe_callback_id =
      analytics_output_probe_pad_->add_buffer_probe_callback(analytics_output_probe_callback_);

  analytics_intput_probe_pad_ = analytics_block_->get_sink_pad();
  metadata_intput_probe_callback_id =
      analytics_intput_probe_pad_->add_buffer_probe_callback(std::make_shared<AnalyticsProcessingStartProbeCallback>());
}

Pipeline::~Pipeline() {
  if (metadata_output_probe_callback_id != UNUSED_CALLBACK_ID) {
    analytics_output_probe_pad_->remove_buffer_probe_callback(metadata_output_probe_callback_id);
  }
  if (metadata_intput_probe_callback_id != UNUSED_CALLBACK_ID) {
    analytics_intput_probe_pad_->remove_buffer_probe_callback(metadata_intput_probe_callback_id);
  }

  gst_object_unref(GST_OBJECT(pipeline));
}

void Pipeline::start() {
  Log::info(LOG_TAG, "Starting pipeline");
  if (state != PipelineState::STOPPED) {
    throw PipelineError("Pipeline cannot be started - invalid state (must be stopped).");
  }

  gst_element_set_state(pipeline, GST_STATE_PLAYING);
  state = PipelineState::PLAYING;
}

void Pipeline::stop() {
  if (state != PipelineState::PLAYING) {
    throw PipelineError("Pipeline cannot be stopped - invalid state (must be playing).");
  }

  Log::info(LOG_TAG, "Stopping pipeline");
  gst_element_send_event(pipeline, gst_event_new_eos());

  // block until the EOS message was detected.
  auto gst_state_change_return_eos = gst_element_get_state(pipeline, NULL, NULL, GST_SECOND * 5);
  Log::info(LOG_TAG, fmt::format("EOS pipeline state change: {}.", magic_enum::enum_name(gst_state_change_return_eos)));
  if (gst_state_change_return_eos == GST_STATE_CHANGE_FAILURE) {
    Log::error(LOG_TAG, fmt::format("Stopping pipeline failed. Failure after waiting for EOS signal."));
    abort();
  }

  auto gst_state_change_return_stop_sync = gst_element_set_state(pipeline, GST_STATE_NULL);
  Log::info(LOG_TAG, fmt::format("Stopping pipeline state change status: {}.",
                                 magic_enum::enum_name(gst_state_change_return_stop_sync)));
  if (gst_state_change_return_stop_sync == GST_STATE_CHANGE_FAILURE) {
    Log::error(LOG_TAG, fmt::format("Stopping pipeline failed. Failure synchronous changing state to NULL."));
    abort();
  }

  auto gst_state_return_after_stop = gst_element_get_state(pipeline, NULL, NULL, GST_SECOND * 5);
  Log::info(LOG_TAG, fmt::format("Stopping pipeline state change after stop: {}.",
                                 magic_enum::enum_name(gst_state_return_after_stop)));

  if (gst_state_return_after_stop == GST_STATE_CHANGE_FAILURE) {
    Log::error(LOG_TAG, fmt::format("Stopping pipeline failed. Failure changing state to NULL."));
    abort();
  }

  state = PipelineState::STOPPED;
  Log::info(LOG_TAG, "Pipeline stopped succesfully.");
}

void Pipeline::build() {
  Log::debug("GStreamerPipeline Build");

  initialize_core_pipeline();

  pipeline_bin->add_child_element(*sources_block_);
  pipeline_bin->add_child_element(*analytics_block_);
  pipeline_bin->add_child_element(*sink_block_);

  ElementLinker::link(*sources_block_, *analytics_block_);
  ElementLinker::link(*analytics_block_, *sink_block_);

  state = PipelineState::STOPPED;
}

void Pipeline::add_bus_listener(const std::string &element_name, std::shared_ptr<bus::EventListener> listener) {
  dispatcher_->register_callback(element_name, listener);
}

void Pipeline::add_source_stream(const StreamEntity &stream_entity) {
  Log::info(LOG_TAG, fmt::format("Adding camera stream [uuid: {}]", stream_entity.uuid));

  if (sources_block_->get_current_sources_num() == 0 && state == PipelineState::STOPPED) {
    start();
  }

  sources_block_->add_stream(stream_entity.uuid, stream_entity.settings);
}

void Pipeline::remove_source_stream(const std::string &camera_uuid) {
  Log::info(LOG_TAG, fmt::format("Removing camera stream [uuid: {}]", camera_uuid));

  sources_block_->remove_stream(camera_uuid);
  if (sources_block_->get_current_sources_num() == 0) {
    Log::info(LOG_TAG, "Removed last source from processing. Stopping the pipeline.");
    stop();

    recreate_source_block();
  }
}

void Pipeline::initialize_core_pipeline() {
  pipeline = gst_pipeline_new(reinterpret_cast<const gchar *>(pipeline_name.data()));
  pipeline_bin = std::make_unique<PipelineBin>(this);

  auto bus = gst_pipeline_get_bus(GST_PIPELINE(pipeline));

  if (dispatcher_.get() == nullptr) {
    const std::string error_message{"EventDispatcher object was not initialized"};
    Log::debug(LOG_TAG, error_message);
    throw NoctuaiError(error_message);
  }

  gst_bus_add_watch(bus, reinterpret_cast<GstBusFunc>(bus_callback), static_cast<void *>(dispatcher_.get()));
  g_object_unref(GST_OBJECT(bus));
  gst_bin_add(GST_BIN(pipeline), pipeline_bin->get_gst_element_ptr());
}

bool Pipeline::has_stream(const UUID &stream_uuid) const { return sources_block_->has_stream(stream_uuid); }

void Pipeline::update_analytics_settings(const settings::AnalyticModules &modules) {
  Log::info(LOG_TAG, "Update analytic settings");
  analytics_block_->update_settings(modules);
}

void Pipeline::snapshot(const std::string &snapshot_name) const {
  Log::info(LOG_TAG, fmt::format("Saving snapshot of the pipeline under: {}", snapshot_name));
  GST_DEBUG_BIN_TO_DOT_FILE_WITH_TS(GST_BIN(pipeline_bin->get_gst_element_ptr()), GST_DEBUG_GRAPH_SHOW_ALL,
                                    snapshot_name.c_str());
}

void Pipeline::enable_software_decoder() {
  Log::info(LOG_TAG, "Enabling software stream decoding");
  GstRegistry *plugins_register = gst_registry_get();

  GstPluginFeature *nvdec = gst_registry_lookup_feature(plugins_register, "nvv4l2decoder");
  if (nvdec != NULL) {
    Log::info(LOG_TAG, "Enabling software stream decoding - found nvv4l2decoder - reducing its rank");
    gst_plugin_feature_set_rank(nvdec, GST_RANK_MARGINAL);
    gst_object_unref(nvdec);
  } else {
    Log::warn(LOG_TAG, "Enabling software stream decoding - did not found nvv4l2decoder");
  }
}

void Pipeline::add_result_probe(const ResultProbe &probe) { analytics_output_probe_callback_->add_partial(probe); }

static bool bus_callback(GstBus *bus, GstMessage *message, void *data) {
  auto dispatcher = reinterpret_cast<bus::EventDispatcher *>(data);

  dispatcher->on_bus_event(bus, message);

  // always return true - this means for gstreamer not to remove this callback.
  return true;
}

void Pipeline::reset_stream(const UUID &stream_id) { sources_block_->reset_stream(stream_id); }

void Pipeline::recreate_source_block() {
  Log::info(LOG_TAG, "Recreating source block");

  ElementLinker::unlink(*sources_block_->get_source_pad(), *analytics_block_->get_sink_pad());

  pipeline_bin->remove_child_element(*sources_block_);
  sources_block_ = std::make_unique<SourceBlock>(pipeline_settings_.processing);
  pipeline_bin->add_child_element(*sources_block_);

  ElementLinker::link(*sources_block_->get_source_pad(), *analytics_block_->get_sink_pad());
}

}