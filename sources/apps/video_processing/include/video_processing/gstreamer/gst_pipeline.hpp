#pragma once
#include <gst/gst.h>
#include <glib.h>

#include "video_processing/gstreamer/element.hpp"
#include "video_processing/gstreamer/bin.hpp"

#include "blocks/source_block.hpp"
#include "blocks/sink_block.hpp"
#include "blocks/analytics_block.hpp"
#include "video_processing/gstreamer/bus/event.hpp"

#include <nct_core/pipeline/pipeline.hpp>
#include <nct_settings/processing.hpp>
#include <nct_administration/context.hpp>

#include <future>
#include <thread>

namespace nct::gstreamer {

enum class PipelineState {
  NOT_INITIALIZED,
  STOPPED,
  PLAYING,
};

class AnalyticsProcessingStartProbeCallback : public IBufferProbeCallbackFunctor {
 public:
  void operator()(GstBuffer *buffer) override;
};

class CombinedProbeCallback : public IBufferProbeCallbackFunctor {
 public:
  void operator()(GstBuffer *buffer) override;
  void add_partial(const ResultProbe &probe);

 private:
  std::vector<ResultProbe> probes_;
};

class Pipeline : public IPipeline {
 public:
  explicit Pipeline(const PipelineSettings &settings);
  ~Pipeline() override;

  void start() override;
  void stop() override;

  void add_bus_listener(const std::string &element_name, std::shared_ptr<bus::EventListener> listener);

  void add_source_stream(const StreamEntity &stream_entity) override;
  void remove_source_stream(const UUID &camera_uuid) override;
  bool has_stream(const UUID &stream_uuid) const override;
  void update_analytics_settings(const settings::AnalyticModules &modules) override;
  void snapshot(const std::string &name) const override;
  void add_result_probe(const ResultProbe &probe) override;
  void reset_stream(const UUID &stream_id) override;

  static void enable_software_decoder();

 private:
  PipelineSettings pipeline_settings_;
  void build();

  std::unique_ptr<IBinElement> pipeline_bin;
  adm::Context &adm_context_;

  std::unique_ptr<SourceBlock> sources_block_;
  std::unique_ptr<AnalyticsBlock> analytics_block_;
  std::unique_ptr<ASinkBlock> sink_block_;

  std::shared_ptr<IPad> analytics_output_probe_pad_;
  CallbackID metadata_output_probe_callback_id = UNUSED_CALLBACK_ID;
  std::shared_ptr<CombinedProbeCallback> analytics_output_probe_callback_;

  std::shared_ptr<IPad> analytics_intput_probe_pad_;
  CallbackID metadata_intput_probe_callback_id = UNUSED_CALLBACK_ID;

  PipelineState state = PipelineState::NOT_INITIALIZED;
  std::unique_ptr<bus::EventDispatcher> dispatcher_;

  // Gstreamer dependencies
  GstElement *pipeline = nullptr;

  void initialize_core_pipeline();
  void recreate_source_block();
};

}
