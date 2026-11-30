#pragma once
#include <string>

namespace nct::communication {

std::string create_sample_heartbeat_json(const std::string &app_uuid,
                                         const std::string &timestamp,
                                         const std::string &streams = "{}");

std::string create_sample_poison_pill_json(const std::string &app_uuid, const std::string &timestamp);

std::string create_sample_startup_json(const std::string &app_uuid,
                                       const std::string &timestamp,
                                       int max_num_streams,
                                       const std::string &state);

std::string create_sample_stream_status_message(const std::string &stream_id,
                                                const std::string &app_id,
                                                const std::string &timestamp,
                                                const std::string &status);

std::string create_sample_analytic_stop_message(const std::string &stream_uuid, const std::string &timestamp);

std::string create_sample_analytic_stop_message(const std::string &stream_uuid,
                                                const std::string &app_uuid,
                                                const std::string &timestamp);

std::string create_sample_start_firesmoke_message(const std::string &stream_uuid,
                                                  const std::string &app_uuid,
                                                  const std::string &timestamp,
                                                  const std::string &uri,
                                                  const std::string &username,
                                                  const std::string &passwd,
                                                  const std::string &fire_threshold,
                                                  const std::string &smoke_threshold,
                                                  const std::string &top_left,
                                                  const std::string &bottom_right);

std::string create_sample_firesmoke_telemetry_message(const std::string &stream_uuid,
                                                      const std::string &app_uuid,
                                                      const std::string &timestamp,
                                                      float fire_confidence,
                                                      const std::string &fire_status,
                                                      float smoke_confidence,
                                                      const std::string &smoke_status);
}