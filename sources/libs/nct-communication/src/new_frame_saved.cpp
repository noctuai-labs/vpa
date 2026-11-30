#include "nct_communication/new_frame_saved.hpp"

namespace nct::communication {

constexpr std::string_view STREAM_ID_FIELD_NAME = "streamId";
constexpr std::string_view TIMESTAMP_FIELD_NAME = "timestamp";
constexpr std::string_view FRAME_PATH_FIELD_NAME = "frameRelPath";
constexpr std::string_view META_PATH_FIELD_NAME = "metaRelPath";

NewFrameSaved NewFrameSavedSerializer::from_json(const nlohmann::json &json_object) const {
  return NewFrameSaved{
      json_object.at(STREAM_ID_FIELD_NAME),
      datetime::from_iso_string(json_object.at(TIMESTAMP_FIELD_NAME)),
      json_object.at(FRAME_PATH_FIELD_NAME),
      json_object.at(META_PATH_FIELD_NAME),
  };
}

nlohmann::json NewFrameSavedSerializer::to_json(const NewFrameSaved &item) const {
  auto json = nlohmann::json::object();

  json[STREAM_ID_FIELD_NAME] = item.stream_id;
  json[TIMESTAMP_FIELD_NAME] = datetime::to_string(item.timestamp);
  json[FRAME_PATH_FIELD_NAME] = item.frame_rel_path;
  json[META_PATH_FIELD_NAME] = item.meta_rel_path;

  return json;
}

}