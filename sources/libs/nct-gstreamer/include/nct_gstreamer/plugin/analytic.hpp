#pragma once

#include <string>
#include <memory>
#include <gst/base/base.h>
#include <nct_core/plugin/plugin_settings.hpp>
#include <nct_core/plugin/workload.hpp>
#include <nct_core/plugin/workload_runner.hpp>
#include <nct_core/utils/gpu_parameters.hpp>
#include <nct_core/exceptions.hpp>
#include <gst/video/video-info.h>
#include <nct_settings/analytics.hpp>

namespace nct::gstreamer::plugin {

struct details {
  static constexpr std::string_view author_url = "Noctuai";
  static constexpr std::string_view package = "noctuai";
  static constexpr std::string_view license = "AGPL-3.0-only";
  static constexpr std::string_view binary_package = "Noctuai plugin";
};

class AnalyticPlugin {
 public:
  AnalyticPlugin(nct::AnalyticPlugin plugin_type);
  virtual ~AnalyticPlugin() = default;
  static void register_in_system(GstElementClass *klass, std::string_view long_name, std::string_view description,
                                 const nct::plugin::PluginSettingsDefinition &settings_definition);

  static void register_in_system(GstElementClass *klass, std::string_view long_name, std::string_view description);

  virtual GstFlowReturn submit_input_buffer(GstBuffer *inbuf);
  virtual GstFlowReturn transform_ip(GstBuffer *inbuf);

  void init(GstBaseTransform *btrans);
  void start();
  void stop();

  void set_property(guint prop_id, const GValue *value);
  void get_property(guint prop_id, GValue *value);

  void set_caps(GstCaps *incaps);
  bool on_event(GstPad *pad, GstObject *parent, GstEvent *event);
  const std::string &get_name() const;

 protected:
  std::string name_;
  nct::AnalyticPlugin plugin_type_;
  GstPad *src_pad = nullptr;
  GstPad *sink_pad = nullptr;
  GstVideoInfo video_info{};
  nct::CUDAParameters cuda_parameters;
  std::unique_ptr<nct::plugin::IPluginSettings> settings_adapter = nullptr;
  std::shared_ptr<nct::ml::AWorkload> workload = nullptr;
  std::unique_ptr<nct::AWorkloadRunner> workload_runner = nullptr;

 private:
  static constexpr std::string_view author = "Noctuai Sp. z O.O.";
  static constexpr std::string_view classification = "AI plugin";

  virtual void initialize() = 0;
  void check_configuration();

  void on_stream_added(GstEvent *event);
  void on_stream_removed(GstEvent *event);
};

// this struct is there to enable "C" style inheritance (which is done by reinterpret casts to types
// that match the first field in the structure... (unfortunately its the GStreamer way).
struct GstWrapper {
  GstBaseTransform base_trans;
  std::unique_ptr<nct::gstreamer::plugin::AnalyticPlugin> plugin;
};

class PluginInitializationError : public nct::NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

}