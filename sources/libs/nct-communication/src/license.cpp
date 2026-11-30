#include "nct_communication/license.hpp"

namespace nct::communication {

namespace {
constexpr std::string_view APP_ID_FIELD_NAME = "appID";
constexpr std::string_view REQUEST_ID_FIELD_NAME = "requestID";
constexpr std::string_view AVAILABLE_ANALYTICS_FIELD_NAME = "enabledAnalytics";
}

LicenseRequest LicenseRequestSerializer::from_json(const nlohmann::json& json) const {
  LicenseRequest request;

  request.app_id = json.at(APP_ID_FIELD_NAME);
  request.request_id = json.at(REQUEST_ID_FIELD_NAME);

  return request;
}

nlohmann::json LicenseRequestSerializer::to_json(const LicenseRequest& object) const {
  auto json = nlohmann::json::object();

  json[APP_ID_FIELD_NAME] = object.app_id;
  json[REQUEST_ID_FIELD_NAME] = object.request_id;

  return json;
}

LicenseResponse LicenseResponseSerializer::from_json(const nlohmann::json& json) const {
  LicenseResponse response;

  response.app_id = json.at(APP_ID_FIELD_NAME);
  response.request_id = json.at(REQUEST_ID_FIELD_NAME);
  response.enabled_analytics = analytics_serializer_.from_json(json.at(AVAILABLE_ANALYTICS_FIELD_NAME));

  return response;
}

nlohmann::json LicenseResponseSerializer::to_json(const LicenseResponse& object) const {
  auto json = nlohmann::json::object();

  json[APP_ID_FIELD_NAME] = object.app_id;
  json[REQUEST_ID_FIELD_NAME] = object.request_id;
  json[AVAILABLE_ANALYTICS_FIELD_NAME] = analytics_serializer_.to_json(object.enabled_analytics);

  return json;
}

}