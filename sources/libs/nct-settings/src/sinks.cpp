#include "nct_settings/sinks.hpp"

#include <nct_core/exceptions.hpp>
#include <fmt/format.h>

namespace nct::settings {

SinkMode to_sink_mode(const std::string &mode) {
  if (mode == "NONE") return SinkMode::NONE;
  if (mode == "RTSP_H264") return SinkMode::RTSP_H264;
  if (mode == "SCREEN_SEPARATED") return SinkMode::SCREEN_SEPARATED;
  if (mode == "SCREEN_TILED") return SinkMode::SCREEN_TILED;
  if (mode == "JPEG_FILE") return SinkMode::JPEG_FILE;

  throw InvalidArgument(fmt::format("Cannot parse sink mode from: \"{}\"", mode));
}

std::optional<std::string> to_rtsp_uri(const std::string &uri) {
  if (uri.empty()) return std::nullopt;
  return uri;
}

SinkSettings SinkSettings::from_strings(const std::string &mode,
                                        const std::string &rtsp_server_uri) {
  auto parsed_mode = to_sink_mode(mode);
  auto parsed_rtsp_uri = to_rtsp_uri(rtsp_server_uri);

  if (parsed_mode == SinkMode::RTSP_H264 && !parsed_rtsp_uri) {
    throw InvalidArgument("Sink Settings must have provided a rtsp server uri if RTSP sink selected.");
  }

  return SinkSettings{
      parsed_mode,
      parsed_rtsp_uri
  };
}

}