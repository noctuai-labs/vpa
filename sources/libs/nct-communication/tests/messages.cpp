#include "messages.hpp"
#include <fmt/format.h>

namespace nct::communication {

std::string create_sample_heartbeat_json(const std::string &app_uuid, const std::string &timestamp, const std::string& streams) {
  return fmt::format("{{\n"
                     "    \"message\": {{\n"
                     "        \"timestamp\": \"{}\",\n"
                     "        \"system\": \"VPA\",\n"
                     "        \"payload\": {{\n"
                     "            \"appID\": \"{}\",\n"
                     "            \"streams\": {}\n"
                     "        }}\n"
                     "    }}\n"
                     "}}",
                     timestamp,
                     app_uuid,
                     streams);
}

std::string create_sample_poison_pill_json(const std::string &app_uuid, const std::string &timestamp) {
  return fmt::format("{{\n"
                     "    \"message\": {{\n"
                     "        \"timestamp\": \"{}\",\n"
                     "        \"system\": \"VPA\",\n"
                     "        \"payload\": {{\n"
                     "            \"appID\": \"{}\"\n"
                     "        }}\n"
                     "    }}\n"
                     "}}",
                     timestamp,
                     app_uuid);
}

std::string create_sample_startup_json(const std::string &app_uuid,
                                       const std::string &timestamp,
                                       int max_num_streams,
                                       const std::string &state) {
  return fmt::format("{{\n"
                     "    \"message\": {{\n"
                     "        \"timestamp\": \"{}\",\n"
                     "        \"system\": \"VPA\",\n"
                     "        \"payload\": {{\n"
                     "            \"appID\": \"{}\",\n"
                     "            \"maxStreams\": {},\n"
                     "            \"compute\": \"gpu\",\n"
                     "            \"analytics\": [\"FireSmoke\"],\n"
                     "            \"state\": \"{}\"\n"
                     "        }}\n"
                     "    }}\n"
                     "}}",
                     timestamp,
                     app_uuid,
                     max_num_streams,
                     state);
}

std::string create_sample_stream_status_message(const std::string &stream_id,
                                                const std::string& app_id,
                                                const std::string &timestamp,
                                                const std::string &status) {
  return fmt::format("{{\n"
                     "    \"message\": {{\n"
                     "        \"timestamp\": \"{}\",\n"
                     "        \"system\": \"VPA\",\n"
                     "        \"payload\": {{\n"
                     "            \"streamID\": \"{}\",\n"
                     "            \"appID\": \"{}\",\n"
                     "            \"status\": \"{}\"\n"
                     "        }}\n"
                     "    }}\n"
                     "}}",
                     timestamp,
                     stream_id,
                     app_id,
                     status);
}

std::string create_sample_analytic_stop_message(const std::string &stream_uuid,
                                                const std::string &app_uuid,
                                                const std::string &timestamp) {
  return fmt::format("{{\n"
                     "    \"message\": {{\n"
                     "        \"timestamp\": \"{}\",\n"
                     "        \"system\": \"Backend\",\n"
                     "        \"payload\": {{\n"
                     "            \"action\": \"STOP\","
                     "            \"streamID\": \"{}\",\n"
                     "            \"appID\": \"{}\",\n"
                     "            \"analytics\": [\"FireSmoke\"]\n"
                     "        }}\n"
                     "    }}\n"
                     "}}",
                     timestamp,
                     stream_uuid,
                     app_uuid);
}

std::string create_sample_analytic_stop_message(const std::string &stream_uuid, const std::string &timestamp) {
  return fmt::format("{{\n"
                     "    \"message\": {{\n"
                     "        \"timestamp\": \"{}\",\n"
                     "        \"system\": \"Backend\",\n"
                     "        \"payload\": {{\n"
                     "            \"action\": \"STOP\",\n"
                     "            \"streamID\": \"{}\",\n"
                     "            \"analytics\": [\"FireSmoke\"]\n"
                     "        }}\n"
                     "    }}\n"
                     "}}",
                     timestamp,
                     stream_uuid);
}

std::string create_sample_start_firesmoke_message(const std::string &stream_uuid,
                                                  const std::string &app_uuid,
                                                  const std::string &timestamp,
                                                  const std::string &uri,
                                                  const std::string &username,
                                                  const std::string &passwd,
                                                  const std::string &fire_threshold,
                                                  const std::string &smoke_threshold,
                                                  const std::string &top_left,
                                                  const std::string &bottom_right) {
  return fmt::format("{{\n"
                     "    \"message\": {{\n"
                     "        \"timestamp\": \"{}\",\n"
                     "        \"system\": \"Backend\",\n"
                     "        \"payload\": {{\n"
                     "            \"action\": \"START\",\n"
                     "            \"streamID\": \"{}\",\n"
                     "            \"appID\": \"{}\",\n"
                     "            \"stream\": {{\n"
                     "                \"uri\": \"{}\",\n"
                     "                \"username\": \"{}\",\n"
                     "                \"password\": \"{}\"\n"
                     "            }},\n"
                     "            \"analytics\": [\"FireSmoke\"],\n"
                     "            \"analytics_settings\": {{\n"
                     "                \"FireSmoke\": {{\n"
                     "                    \"fireThreshold\": {},\n"
                     "                    \"smokeThreshold\": {},\n"
                     "                    \"roiRect\":{{\n"
                     "                         \"topLeft\": {},\n"
                     "                         \"bottomRight\": {}\n"
                     "                    }}\n"
                     "                }}\n"
                     "            }}\n"
                     "        }}\n"
                     "    }}\n"
                     "}}",
                     timestamp,
                     stream_uuid,
                     app_uuid,
                     uri,
                     username,
                     passwd,
                     fire_threshold,
                     smoke_threshold,
                     top_left,
                     bottom_right);
}

std::string create_sample_firesmoke_telemetry_message(const std::string &stream_uuid,
                                                      const std::string &app_uuid,
                                                      const std::string &timestamp,
                                                      float fire_confidence,
                                                      const std::string &fire_status,
                                                      float smoke_confidence,
                                                      const std::string &smoke_status) {

  return fmt::format("{{\n"
                     "    \"message\": {{\n"
                     "        \"system\": \"VPA\",\n"
                     "        \"timestamp\": \"{}\",\n"
                     "        \"payload\": {{\n"
                     "            \"timestamp\": \"{}\",\n"
                     "            \"streamID\": \"{}\",\n"
                     "            \"appID\": \"{}\",\n"
                     "            \"resolution\": {{\"width\": 200, \"height\":100}},\n"
                     "            \"analytics\": {{\n"
                     "                \"firesmoke\": {{\n"
                     "                    \"value\": {{\n"
                     "                        \"fireConfidence\": {},\n"
                     "                        \"fireStatus\": \"{}\",\n"
                     "                        \"smokeConfidence\": {},\n"
                     "                        \"smokeStatus\": \"{}\"\n"
                     "                    }}\n"
                     "                }}\n"
                     "            }}\n"
                     "        }}\n"
                     "    }}\n"
                     "}}",
                     timestamp,
                     timestamp,
                     stream_uuid,
                     app_uuid,
                     fire_confidence,
                     fire_status,
                     smoke_confidence,
                     smoke_status);
}

}