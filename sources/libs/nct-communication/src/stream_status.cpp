#include "nct_communication/stream_status.hpp"
#include "nct_administration/context.hpp"

namespace nct::communication {

namespace {
constexpr std::string_view STREAM_ID_FIELD_NAME = "streamID";
constexpr std::string_view APP_ID_FIELD_NAME = "appID";
constexpr std::string_view STREAM_STATUS_FIELD_NAME = "status";
}

StreamStatus StreamStatusSerializer::from_json(const nlohmann::json &json) const {
  return StreamStatus{json.at(STREAM_ID_FIELD_NAME), json.at(APP_ID_FIELD_NAME),
                      stream_state_serializer_.from_json(json.at(STREAM_STATUS_FIELD_NAME))};
}

nlohmann::json StreamStatusSerializer::to_json(const StreamStatus &object) const {
  auto json = nlohmann::json();

  json[STREAM_ID_FIELD_NAME] = object.stream_uuid;
  json[APP_ID_FIELD_NAME] = object.app_id;
  json[STREAM_STATUS_FIELD_NAME] = stream_state_serializer_.to_json(object.status);

  return json;
}

}