#pragma once
#include <boost/program_options.hpp>
#include <boost/algorithm/string.hpp>
#include <iostream>
#include <nct_core/utils/env.hpp>

namespace nct {
namespace po = boost::program_options;

bool use_software_decoder() {
  auto env_value = EnvProvider::get("VPA_DECODING_COMPUTE", "gpu");
  boost::algorithm::to_lower(env_value);
  return env_value == "cpu";
}
bool is_tracker_disabled() {
  auto env_value = EnvProvider::get("VPA_USE_TRACKER", "YES");
  boost::algorithm::to_lower(env_value);
  return env_value == "no";
}

bool use_one_app_licensing() {
  auto env_value = EnvProvider::get("VPA_ONE_APP", "NO");
  boost::algorithm::to_lower(env_value);
  return env_value == "yes";
}

class ProgramOptions {
 public:
  ProgramOptions(int argc, char *argv[])
      : argc(argc), argv(argv), description_(po::options_description("Noctuai Video Processing Application (VPA)")) {
    register_options();
  }

  /**
   * Returns true if program options are valid or set runtime.
   */
  bool parse() {
    po::store(po::parse_command_line(argc, argv, description_), vm_);
    po::notify(vm_);

    if (vm_.count("help")) {
      std::cout << description_ << "\n";
      return false;
    }

    return true;
  }

  int heartbeat_interval_ms;
  int max_num_streams;
  std::string app_id;
  std::string stream_config_path;
  bool is_offline{false};
  bool software_decoding{false};
  bool disable_tracker{false};
  std::string sink_mode;
  std::string rtsp_server_uri;
  std::string analytics;
  bool one_app_licensing{false};

 private:
  int argc;
  char **argv;
  po::variables_map vm_;
  po::options_description description_;

  // clang-format off
  void register_options() {
    description_.add_options()
        ("help,h", "Produce this help message.")
        ("streams,s",
         po::value<std::string>(&stream_config_path)->default_value(""),
         "Location of the stream config file."
        )
        ("max_streams",
         po::value<int>(&max_num_streams)->default_value(EnvProvider::get("MAX_CONCURRENT_STREAMS", 40)),
         "Maximum number of concurrent processing streams."
        )
        ("app_id",
         po::value<std::string>(&app_id)->default_value(""),
         "App ID. If left empty, the UUID will be generated."
        )
        ("heartbeat_ms",
         po::value<int>(&heartbeat_interval_ms)->default_value(EnvProvider::get("HEARTBEAT_INTERVAL_MS", 1000)),
         "Heartbeat message interval [milliseconds]."
        )
        ("offline",
         po::bool_switch(&is_offline)->default_value(false),
         "Run app in offline mode")
        ("software_decoding",
         po::bool_switch(&software_decoding)->default_value(use_software_decoder()),
         "Use software decoders for streams")
        ("sink_mode",
         po::value<std::string>(&sink_mode)->default_value(EnvProvider::get("VPA_SINK_MODE", "NONE")),
         "Application sink mode: Can be one of 'NONE', 'SCREEN_TILED', 'SCREEN_SEPARATED' 'RTSP_H264', 'FILE_JPEG'")
        ("rtsp_uri",
         po::value<std::string>(&rtsp_server_uri)->default_value(EnvProvider::get("VPA_RTSP_SERVER_URI", "")),
         "RTSP server uri to publish stream - only in case of using RTSP_* sink")
        ("analytics",
         po::value<std::string>(&analytics)->default_value(EnvProvider::get("VPA_ENABLED_ANALYTICS", "")),
         "List comma separated analytics names")
        ("disable_tracker",
        po::bool_switch(&disable_tracker)->default_value(is_tracker_disabled()),
        "Run application with tracker in the pipeline")
        ("one_app_licensing",
        po::bool_switch(&one_app_licensing)->default_value(use_one_app_licensing()),
        "Switch whether to use one app licensing or use env variable");
  }
  // clang-format on
};

}
