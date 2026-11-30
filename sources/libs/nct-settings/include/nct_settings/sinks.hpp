#pragma once
#include <nct_settings/settings.hpp>
#include <optional>

namespace nct::settings {

enum class SinkMode {
  NONE,
  RTSP_H264,
  SCREEN_SEPARATED,
  SCREEN_TILED,
  JPEG_FILE
};

struct SinkSettings {
  SinkMode mode;
  std::optional<std::string> rtsp_server_uri;

  static SinkSettings from_strings(
      const std::string& mode,
      const std::string& rtsp_server_uri
  );
};

}