#include "nct_communication/analytic_control_response.hpp"
#include <magic_enum.hpp>
#include <fmt/format.h>

namespace nct::communication {

namespace {
constexpr std::string_view STATUS_FIELD_NAME = "status";
constexpr std::string_view REQUEST_ID_FIELD_NAME = "requestID";
constexpr std::string_view APP_ID_FIELD_NAME = "appID";
constexpr std::string_view DETAILS_FIELD_NAME = "details";
}

AnalyticControlProcessingStatus AnalyticControlProcessingStatusSerializer::from_json(const nlohmann::json& json) const {
  const std::string enum_string = json;
  const auto parsed = magic_enum::enum_cast<AnalyticControlProcessingStatus>(enum_string);
  if (parsed.has_value()) {
    return parsed.value();
  }
  throw TypeError{fmt::format("AnalyticControlProcessingStatus - unknown enum value: {}", enum_string)};
}
nlohmann::json AnalyticControlProcessingStatusSerializer::to_json(const AnalyticControlProcessingStatus& object) const {
  return magic_enum::enum_name(object);
}

AnalyticControlResponse AnalyticControlResponseSerializer::from_json(const nlohmann::json& json) const {
  const auto status = analytic_control_processing_status_serializer_.from_json(json.at(STATUS_FIELD_NAME));
  const auto details = get_basic_optional<std::string>(json, std::string(DETAILS_FIELD_NAME));
  const std::string request_uuid = json.at(REQUEST_ID_FIELD_NAME);
  const std::string app_id = json.at(APP_ID_FIELD_NAME);

  return AnalyticControlResponse{request_uuid, app_id, status, details};
}

nlohmann::json AnalyticControlResponseSerializer::to_json(const AnalyticControlResponse& object) const {
  auto json = nlohmann::json::object();

  json[REQUEST_ID_FIELD_NAME] = object.request_id;
  json[STATUS_FIELD_NAME] = analytic_control_processing_status_serializer_.to_json(object.status);
  json[DETAILS_FIELD_NAME] = to_json_basic_optional(object.details);
  json[APP_ID_FIELD_NAME] = object.app_id;

  return json;
}

}