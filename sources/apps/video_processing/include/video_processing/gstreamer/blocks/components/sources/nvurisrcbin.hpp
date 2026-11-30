#pragma once

#include "video_processing/gstreamer/element.hpp"
#include "video_processing/gstreamer/simple_element.hpp"
#include "video_processing/gstreamer/blocks/components/source.hpp"

#include <nct_administration/context.hpp>
#include <nct_core/utils/env.hpp>
#include <glib.h>

namespace nct::gstreamer {

class Nvurisrcbin : public virtual SimpleElement {
 public:
  explicit Nvurisrcbin(const UUID &stream_uuid, const StreamSettings &stream_settings)
      : SimpleElement(factory_name), camera_uuid_(stream_uuid) {
    auto rtp_protocol_env = EnvProvider::get(ENV_NAME_RTP_TRANSPORT, "none");
    auto rtp_protocol = RTSPStreamProtocol::TCP_UDP;

    if (rtp_protocol_env == "none") {
      rtp_protocol = stream_settings.rtsp_stream_protocol;
    } else if (rtp_protocol_env == "tcp-only") {
      rtp_protocol = RTSPStreamProtocol::TCP;
    } else {
      rtp_protocol = RTSPStreamProtocol::TCP_UDP;
    }

    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "select-rtp-protocol",
                 to_connection_protocol_int(rtp_protocol), nullptr);
    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "latency", stream_settings.latency_ms, nullptr);
    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "rtsp-reconnect-interval",
                 stream_settings.reconnect_interval_sec, nullptr);
    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "async-handling", TRUE, nullptr);
    const auto drop_frame_interval = EnvProvider::get(ENV_NAME_RTSP_DROP_FRAME_INTERVAL, 0);
    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "drop-frame-interval", drop_frame_interval, nullptr);
    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "cudadec-memtype", 0, nullptr);  // 0 means cuda-device

    if (adm::Context::get_instance().app_mode_provider.get_app_mode() == adm::AppMode::ONLINE) {
      set_rtsp_source(stream_settings);
    } else {
      g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "uri", stream_settings.uri.c_str(), nullptr);
    }
  }

  static constexpr std::string_view factory_name = "nvurisrcbin";

 private:
  static constexpr std::string_view LOG_TAG = factory_name;
  static constexpr std::string_view ENV_NAME_RTP_TRANSPORT = "VPA_RTP_TRANSPORT_PROTOCOL";
  static constexpr std::string_view ENV_NAME_RTSP_DROP_FRAME_INTERVAL = "VPA_RTSP_DROP_FRAME_INTERVAL";

  static constexpr int RTP_PROTOCOL_TCP_ONLY = 4;
  static constexpr int RTP_PROTOCOL_TCP_UDP = 0;

  UUID camera_uuid_;

  void set_rtsp_source(const StreamSettings &stream_config) {
    auto uri = create_uri(stream_config);

    g_object_set(GST_OBJECT(element_ptr->get_gst_element_ptr()), "uri", uri.c_str(), nullptr);
  }

  static int to_connection_protocol_int(RTSPStreamProtocol protocol) {
    switch (protocol) {
      case RTSPStreamProtocol::TCP:
        return RTP_PROTOCOL_TCP_ONLY;
      case RTSPStreamProtocol::TCP_UDP:
        return RTP_PROTOCOL_TCP_UDP;
    }
    Log::warn(LOG_TAG, "Invalid RTSP connection protocol. Back to default: TCP_UDP");
    return RTP_PROTOCOL_TCP_UDP;
  }

  static std::string escape_uri_chars(const std::string &val) {
    auto ptr_ = g_uri_escape_string(val.data(), nullptr, true);
    auto escaped = std::string(ptr_);
    free(ptr_);

    return escaped;
  }

  static std::string create_uri(const StreamSettings &stream_config) {
    if (stream_config.has_credentials()) {
      auto address = stream_config.uri.substr(7);
      auto username = escape_uri_chars(stream_config.username);
      auto password = escape_uri_chars(stream_config.password);
      return "rtsp://" + username + ':' + password + '@' + address;
    }

    return stream_config.uri;
  }
};

}