#include "video_processing/gstreamer/gst_pipeline.hpp"

#include <nct_core/log.hpp>
#include <nct_core/utils/uuid.hpp>
#include <nct_core/pipeline/pipeline.hpp>
#include <nct_core/utils/filesystem.hpp>
#include <nct_kafka/kafka_broker_connector.h>
#include <nct_communication/broker.hpp>
#include <nct_communication/external_broker.hpp>
#include <nct_observability/prometheus_client.hpp>

#include <csignal>
#include "command_line_options.hpp"
#include "video_processing/pipeline_starter.hpp"

#include "video_processing/configs/source.hpp"
#include "video_processing/communication/heartbeat_sender.hpp"
#include "video_processing/communication/poison_pill_handler.hpp"
#include "video_processing/communication/analytic_request_handler.hpp"
#include "video_processing/communication/analytic_control_handler.hpp"

#include <nct_administration/pipeline_monitor.hpp>
#include <nct_administration/context.hpp>
#include <nct_administration/stream_reconnector.hpp>

#include <unistd.h>
#include <boost/algorithm/string.hpp>

#include <fmt/format.h>
#include <fmt/ostream.h>

using namespace nct;
using namespace nct::communication;

constexpr std::string_view LOG_TAG = "MAIN";

std::function<void(int)> shutdown_handler;
std::function<void(int)> abort_handler;

void sigint_handler(int signal_code) {
  if (shutdown_handler) {
    shutdown_handler(signal_code);
  }
}

void sigabrt_handler(int signal_code) {
  if (abort_handler) {
    abort_handler(signal_code);
  }
}

Analytics parse_analytics(const std::string &analytics_list_str) {
  Analytics result;

  if (!analytics_list_str.empty()) {
    std::vector<std::string> analytics_str;
    boost::split(analytics_str, analytics_list_str, boost::is_any_of(","));

    for (const auto &analytic_str : analytics_str) {
      auto analytic = analytic_task_from_string(analytic_str);
      if (analytic.has_value()) {
        result.insert(analytic.value());
      } else {
        Log::error(LOG_TAG, fmt::format("Invalid analytic type: {}", analytic_str));
        abort();
      }
    }
  }

  Log::info(LOG_TAG, fmt::format("Requested analytics: {}", result));
  return result;
}

settings::Processing build_processing_settings(const ProgramOptions &options) {
  settings::Processing processing;
  processing.processing_resolution = Resolution(1920, 1080);
  processing.use_tracker = !options.disable_tracker;
  processing.max_num_streams = options.max_num_streams;
  processing.input_live = !options.is_offline;
  processing.analytics = parse_analytics(options.analytics);

  if (options.software_decoding) {
    processing.decoding_compute = settings::DecodingCompute::CPU;
    gstreamer::Pipeline::enable_software_decoder();
  } else {
    processing.decoding_compute = settings::DecodingCompute::GPU;
  }

  return processing;
}

settings::SinkSettings build_sink_settings(const ProgramOptions &options) {
  using settings::SinkSettings;

  return SinkSettings::from_strings(options.sink_mode, options.rtsp_server_uri);
}

int main(int argc, char *argv[]) {
  Log::set_app_name("vpa");
  GMainLoop *g_main_loop{nullptr};
  auto options = ProgramOptions(argc, argv);
  if (!options.parse()) {
    quick_exit(EXIT_FAILURE);
  }

  Log::set_level(EnvProvider::get("VPA_LOG_LEVEL", 3));

  auto &context = adm::Context::get_instance();

  if (!options.app_id.empty()) {
    context.app_id_provider.override(options.app_id);
  }

  if (options.is_offline) {
    context.app_mode_provider.set_app_mode(adm::AppMode::OFFLINE);
  }

  signal(SIGINT, sigint_handler);
  signal(SIGABRT, sigabrt_handler);

  Log::info("Initializing GStreamer");
  if (GError * g_init_error; !gst_init_check(nullptr, nullptr, &g_init_error)) {
    Log::error(LOG_TAG, fmt::format("Failed to initialize GStreamer [{}]", g_init_error->message));
    exit(EXIT_FAILURE);
  }

  auto worker_thread = std::thread([&g_main_loop]() {
    g_main_loop = g_main_loop_new(nullptr, false);
    g_main_loop_run(g_main_loop);
  });

  Log::info("Gstreamer initialized succesfully");

  Log::info(LOG_TAG, fmt::format("VPA (version: {}) application started! [AppID: {}] [PID: {}]", PROJECT_VPA_VERSION,
                                 context.app_id_provider.get(), getpid()));

  communication::AppBroker &app_broker = communication::AppBroker::get_instance();
  communication::ExternalBroker external_broker(
      std::make_unique<communication::KafkaBrokerConnectorV2>(context.app_id_provider.get()));

  auto pipeline_settings = PipelineSettings{build_processing_settings(options), build_sink_settings(options)};

  HeartbeatInformer heartbeat(options.heartbeat_interval_ms);

  auto poison_pill_connection = app_broker.on_poison_pill(PoisonPillHandler());
  auto analytic_request_connection = app_broker.on_analytic_request(AnalyticRequestHandler());
  auto analytic_control_connection = app_broker.on_analytic_control(AnalyticControlHandler());
  auto stream_reconnector_connection = app_broker.on_stream_status(adm::StreamReconnector());

  // below call of "get_instance()" is necessary to create PrometheusClient server
  // before publishing the first Prometheus message
  observability::PrometheusClient::get_instance();
  auto observability_wrapper = [](const communication::ObservabilityMessage &message) {
    observability::PrometheusClient::get_instance()(message);
  };
  auto observability_connection = app_broker.on_performance_message(observability_wrapper);

  shutdown_handler = [&context, &app_broker, &external_broker, &g_main_loop](int signal_code) {
    Log::info(LOG_TAG, fmt::format("Caught SIGINT signal [code: {}]", signal_code));

    const auto enabled_streams = context.pipeline_manager.get_running_streams();

    for (const auto stream_uuid : enabled_streams) {
      Log::info(LOG_TAG, fmt::format("During sigint [{}] stream was present", stream_uuid));
      app_broker.publish(StreamStatus{stream_uuid, context.app_id_provider.get(), StreamState::REMOVED});
    }

    external_broker.flush();
    g_main_loop_quit(g_main_loop);
    Log::info(LOG_TAG, "Kafka flushed");
    quick_exit(EXIT_FAILURE);
  };

  abort_handler = [&context, &app_broker, &external_broker](int signal_code) {
    Log::info(LOG_TAG, fmt::format("Caught SIGABRT signal [code: {}]", signal_code));
    const auto enabled_streams = context.pipeline_manager.get_running_streams();

    for (const auto stream_uuid : enabled_streams) {
      Log::info(LOG_TAG, fmt::format("During abort [{}] stream was present", stream_uuid));
      app_broker.publish(StreamStatus{stream_uuid, context.app_id_provider.get(), StreamState::REMOVED});
    }

    external_broker.flush();
    Log::info(LOG_TAG, "Kafka flushed");
    quick_exit(EXIT_FAILURE);
  };

  auto starter = PipelineStarter(pipeline_settings, options.one_app_licensing, [&options, &context]() {
    Log::info(LOG_TAG, fmt::format("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"));
    Log::info(LOG_TAG, fmt::format("~~~~~~~~~~~~~~~VPA is now operational - ready to accept the streams"));
    Log::info(LOG_TAG, fmt::format("~~~~~~~~~~~~~~~VPA app_id: {}", context.app_id_provider.get()));
    Log::info(LOG_TAG, fmt::format("~~~~~~~~~~~~~~~VPA version: {}", PROJECT_VPA_VERSION));
    Log::info(LOG_TAG, fmt::format("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"));

    if (!options.stream_config_path.empty()) {
      auto stream_settings_content = Filesystem::read_string(options.stream_config_path);
      const ProcessedStreamsSerializer serializer;
      const auto streams = serializer.from_json_string(stream_settings_content);

      if (!streams.has_value()) {
        Log::error(LOG_TAG,
                   fmt::format("Failed to parse the initial streams configuration: {}", stream_settings_content));
        abort();
      }

      for (const auto &[stream_uuid, stream] : *streams) {
        context.pipeline_manager.enable_analytics(stream_uuid, stream.stream_settings, stream.analytic_settings);
      }
    }
  });

  worker_thread.join();
  return 0;
}
