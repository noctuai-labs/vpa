#include "nct_gstreamer/plugin/analytic.hpp"

#include <nct_core/log.hpp>
#include <nct_core/plugin/plugin_settings.hpp>
#include <nct_administration/context.hpp>

#include <fmt/format.h>
#include <fmt/ostream.h>
#include <gst-nvevent.h>
#include <gst/video/video-format.h>

#include <string_view>

using namespace nct::gstreamer::plugin;
using nct::plugin::PluginSettingsDefinition;
using nct::Log;

constexpr std::string_view LOG_TAG = "GST_PLUGIN";
static GQuark _dsmeta_quark = 0;

// the configuration of the GStreamer Analytics plugin
// There is no way to use std::string_view because of the way how the GST macros are resolved.

#define GST_CAPS_COLOR_FORMAT "{ NV12, RGBA, I420 }"
#define GST_CAPS_FEATURE_MEMORY_NVMM "memory:NVMM"

static GstStaticPadTemplate sink_template =
    GST_STATIC_PAD_TEMPLATE(
        "sink", GST_PAD_SINK, GST_PAD_ALWAYS,
        GST_STATIC_CAPS(GST_VIDEO_CAPS_MAKE_WITH_FEATURES(
            GST_CAPS_FEATURE_MEMORY_NVMM, GST_CAPS_COLOR_FORMAT)));

static GstStaticPadTemplate src_template =
    GST_STATIC_PAD_TEMPLATE(
        "src", GST_PAD_SRC, GST_PAD_ALWAYS,
        GST_STATIC_CAPS(GST_VIDEO_CAPS_MAKE_WITH_FEATURES(
            GST_CAPS_FEATURE_MEMORY_NVMM, GST_CAPS_COLOR_FORMAT)));

static void plugin_set_property(GObject *object,
                                guint prop_id,
                                const GValue *value,
                                GParamSpec *pspec);

static void plugin_get_property(GObject *object,
                                guint prop_id,
                                GValue *value,
                                GParamSpec *pspec);

static gboolean plugin_set_caps(GstBaseTransform *btrans,
                                GstCaps *incaps, GstCaps *outcaps);

static gboolean plugin_start(GstBaseTransform *btrans);

static gboolean plugin_stop(GstBaseTransform *btrans);

static GstFlowReturn plugin_submit_buffer(GstBaseTransform *btrans,
                                          gboolean discont, GstBuffer *inbuf);

static GstFlowReturn plugin_generate_output(GstBaseTransform *btrans, GstBuffer **outbuf);

static GstFlowReturn plugin_transform_ip(GstBaseTransform *btrans, GstBuffer *inbuf);

static gboolean plugin_on_event(GstPad *pad, GstObject *parent, GstEvent *event);

AnalyticPlugin::AnalyticPlugin(nct::AnalyticPlugin plugin_type) :
    plugin_type_(plugin_type),
    cuda_parameters(nct::CUDAParameters(0)),
    name_(fmt::format("{}", plugin_type)) {

}

void AnalyticPlugin::register_in_system(GstElementClass *klass,
                                        std::string_view long_name,
                                        std::string_view description) {
  /* Indicates we want to use DS buf api */
  g_setenv("DS_NEW_BUFAPI", "1", TRUE);

  /* Set sink and src pad capabilities */
  gst_element_class_add_pad_template(
      klass,
      gst_static_pad_template_get(&src_template));
  gst_element_class_add_pad_template(
      klass,
      gst_static_pad_template_get(&sink_template));

  auto *gstbasetransform_class = reinterpret_cast<GstBaseTransformClass *>(klass);

  gstbasetransform_class->set_caps = GST_DEBUG_FUNCPTR(plugin_set_caps);
  gstbasetransform_class->start = GST_DEBUG_FUNCPTR(plugin_start);
  gstbasetransform_class->stop = GST_DEBUG_FUNCPTR(plugin_stop);
  gstbasetransform_class->transform_ip = GST_DEBUG_FUNCPTR(plugin_transform_ip);
//  gstbasetransform_class->submit_input_buffer = GST_DEBUG_FUNCPTR(plugin_submit_buffer);
//  gstbasetransform_class->generate_output = GST_DEBUG_FUNCPTR(plugin_generate_output);

  gst_element_class_set_details_simple(
      klass,
      long_name.data(),
      classification.data(),
      description.data(),
      author.data());
}

void AnalyticPlugin::register_in_system(GstElementClass *klass,
                                        std::string_view long_name,
                                        std::string_view description,
                                        const PluginSettingsDefinition &settings_definition) {
  register_in_system(klass, long_name, description);

  auto gobject_class = reinterpret_cast<GObjectClass *>(klass);
  gobject_class->set_property = GST_DEBUG_FUNCPTR(plugin_set_property);
  gobject_class->get_property = GST_DEBUG_FUNCPTR(plugin_get_property);
  settings_definition.install(gobject_class);
}

void AnalyticPlugin::check_configuration() {
  if (settings_adapter == nullptr) {
    Log::warn(LOG_TAG, "Analytic plugin does not have settings adapter (its optional, but recommended)!");
  }

  if (workload_runner == nullptr) {
    Log::error(LOG_TAG, "Analytic plugin is not configured correctly - missing workload runner!");
    throw PluginInitializationError("Analytic plugin does not have workload runner!");
  }

  if (workload == nullptr) {
    Log::error(LOG_TAG, "Analytic plugin is not configured correctly - missing workload!");
    throw PluginInitializationError("Analytic plugin does not have workload!");
  }
}

void AnalyticPlugin::init(GstBaseTransform *btrans) {
  Log::info(LOG_TAG, fmt::format("Initializing analytic plugin [{}]", name_));
  auto &pipeline_monitor = adm::Context::get_instance().pipeline_monitor;

  if (!_dsmeta_quark)
    _dsmeta_quark = g_quark_from_static_string("nvdsmeta");

  gst_base_transform_set_in_place(btrans, true);
  gst_base_transform_set_passthrough(btrans, true);

  src_pad = GST_BASE_TRANSFORM_SRC_PAD (btrans);
  sink_pad = GST_BASE_TRANSFORM_SINK_PAD(btrans);

  gst_pad_set_event_function(sink_pad, plugin_on_event);

  initialize();
  workload->init();
  check_configuration();

  pipeline_monitor.report_plugin_initialized(plugin_type_);
}

void AnalyticPlugin::start() {
  Log::info(LOG_TAG, fmt::format("Starting analytic plugin [{}]", name_));
  workload_runner->start();
}

void AnalyticPlugin::stop() {
  Log::info(LOG_TAG, fmt::format("Stopping analytic plugin [{}]", name_));
  workload_runner->stop();
}

void AnalyticPlugin::set_property(guint prop_id, const GValue *value) {
  Log::debug(LOG_TAG, fmt::format("Setting property [{}, id: {}]", name_, prop_id));
  settings_adapter->on_settings_change(prop_id, value);
}

void AnalyticPlugin::get_property(guint prop_id, GValue *value) {
  Log::debug(LOG_TAG, fmt::format("Getting property [{}, id: {}]", name_, prop_id));
  settings_adapter->get_value(prop_id, value);
}

GstFlowReturn AnalyticPlugin::submit_input_buffer(GstBuffer *inbuf) {
  Log::debug(LOG_TAG, fmt::format("Submitted input buffer [{}][pts: {}]", name_, inbuf->pts));

  workload_runner->submit_batch_buffer(inbuf);

  return (workload_runner->get_processing_status() == ProcessingStatus::OK) ? GST_FLOW_OK : GST_FLOW_ERROR;
}

GstFlowReturn AnalyticPlugin::transform_ip(GstBuffer *inbuf) {
  Log::debug(LOG_TAG, fmt::format("Transform IP for input buffer [{}][pts: {}]", name_, inbuf->pts));

  workload_runner->submit_batch_buffer(inbuf);

  return (workload_runner->get_processing_status() == ProcessingStatus::OK) ? GST_FLOW_OK : GST_FLOW_ERROR;
}

void AnalyticPlugin::set_caps(GstCaps *incaps) {
  gst_video_info_from_caps(&video_info, incaps);
}

bool AnalyticPlugin::on_event(GstPad *pad, GstObject *parent, GstEvent *event) {
  switch (static_cast<unsigned>(GST_EVENT_TYPE(event))) {
    case GST_EVENT_CAPS:
      // GST_EVENT_CAPS is not forwarded by default (its GStreamer specific thing, if you register your own handler
      // this specific event is not forwarded by default - even if `gst_pad_event_default` is called).
      return gst_pad_push_event(src_pad, event);
    case GST_NVEVENT_PAD_ADDED:on_stream_added(event);
      break;
    case GST_NVEVENT_PAD_DELETED:on_stream_removed(event);
      break;
    default: break;
  }

  return gst_pad_event_default(pad, parent, event);
}

void AnalyticPlugin::on_stream_added(GstEvent *event) {
  uint32_t source_id;
  gst_nvevent_parse_pad_added(event, &source_id);
  Log::info(LOG_TAG, fmt::format("Plugin [{}] received pad added event from muxer [source_id: {}].", name_, source_id));

  workload->on_stream_added(source_id);
}

void AnalyticPlugin::on_stream_removed(GstEvent *event) {
  uint32_t source_id;
  gst_nvevent_parse_pad_deleted(event, &source_id);
  Log::info(LOG_TAG,
            fmt::format("Plugin [{}] received pad deleted event from muxer [source_id: {}].", name_, source_id));

  workload->on_stream_removed(source_id);
  workload_runner->clear();
}

const std::string &AnalyticPlugin::get_name() const {
  return name_;
}

void plugin_set_property(GObject *object,
                         guint prop_id,
                         const GValue *value,
                         GParamSpec *pspec) {
  auto &plugin = reinterpret_cast<GstWrapper *>(object)->plugin;
  Log::info(LOG_TAG, fmt::format("Setting property [gst id: {}]", prop_id));
  plugin->set_property(prop_id, value);
}

void plugin_get_property(GObject *object,
                         guint prop_id,
                         GValue *value,
                         GParamSpec *pspec) {
  auto &plugin = reinterpret_cast<GstWrapper *>(object)->plugin;
  Log::info(LOG_TAG, fmt::format("Getting property [gst id: {}]", prop_id));
  plugin->get_property(prop_id, value);
}

static gboolean plugin_set_caps(GstBaseTransform *btrans,
                                GstCaps *incaps, GstCaps *outcaps) {
  auto &plugin = reinterpret_cast<GstWrapper *>(btrans)->plugin;
  Log::info(LOG_TAG, fmt::format("Setting caps [{}]", plugin->get_name()));

  plugin->set_caps(incaps);
  return true;
}

static gboolean plugin_start(GstBaseTransform *btrans) {
  auto &plugin = reinterpret_cast<GstWrapper *>(btrans)->plugin;
  Log::info(LOG_TAG, fmt::format("Starting plugin [{}]", plugin->get_name()));

  plugin->start();
  return true;
}

static gboolean plugin_stop(GstBaseTransform *btrans) {
  auto &plugin = reinterpret_cast<GstWrapper *>(btrans)->plugin;
  Log::info(LOG_TAG, fmt::format("Stopping plugin [{}]", plugin->get_name()));

  plugin->stop();
  return true;
}

static GstFlowReturn plugin_submit_buffer(GstBaseTransform *btrans,
                                          gboolean discont, GstBuffer *inbuf) {
  auto &plugin = reinterpret_cast<GstWrapper *>(btrans)->plugin;

  return plugin->submit_input_buffer(inbuf);
}

static GstFlowReturn plugin_transform_ip(GstBaseTransform *btrans,
                                         GstBuffer *inbuf) {
  auto &plugin = reinterpret_cast<GstWrapper *>(btrans)->plugin;

  return plugin->transform_ip(inbuf);
}

static GstFlowReturn plugin_generate_output(GstBaseTransform *btrans, GstBuffer **outbuf) {
  return GstFlowReturn::GST_FLOW_OK;
}

static gboolean plugin_on_event(GstPad *pad, GstObject *parent, GstEvent *event) {
  auto &plugin = reinterpret_cast<GstWrapper *>(parent)->plugin;

  return plugin->on_event(pad, parent, event);
}
