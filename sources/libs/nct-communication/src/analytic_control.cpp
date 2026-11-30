#include "nct_communication/analytic_control.hpp"

namespace nct::communication {

namespace {
constexpr std::string_view APP_ID_FIELD_NAME = "appID";
constexpr std::string_view REQUEST_ID_FIELD_NAME = "requestID";
constexpr std::string_view STREAMS_FIELD_NAME = "streams";
}

AnalyticControl AnalyticControlSerializer::from_json(const nlohmann::json& json) const {
  const UUID request_id = json.at(REQUEST_ID_FIELD_NAME);
  const UUID app_id = json.at(APP_ID_FIELD_NAME);
  const auto streams = analyzed_streams_serializer_.from_json(json.at(STREAMS_FIELD_NAME));

  return AnalyticControl{request_id, app_id, streams};
}

nlohmann::json AnalyticControlSerializer::to_json(const AnalyticControl& object) const {
  auto json = nlohmann::json::object();
  json[REQUEST_ID_FIELD_NAME] = object.request_id;
  json[APP_ID_FIELD_NAME] = object.app_id;
  json[STREAMS_FIELD_NAME] = analyzed_streams_serializer_.to_json(object.streams);

  return json;
}

}