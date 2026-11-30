#include "video_processing/configs/source.hpp"

namespace nct {

constexpr std::string_view STREAM_FIELD_NAME = "stream";
constexpr std::string_view ANALYTICS_FIELD_NAME = "analytics";

ProcessedStreams ProcessedStreamsSerializer::from_json(const nlohmann::json &json) const {
  ProcessedStreams processed_streams;

  for (const auto &[key, stream_json] : json.items()) {
    processed_streams.insert(std::make_pair(
        key, ProcessedStream{stream_settings_serializer_.from_json(stream_json.at(STREAM_FIELD_NAME)),
                             stream_analytics_settings_serializer_.from_json(stream_json.at(ANALYTICS_FIELD_NAME))}));
  }

  return processed_streams;
}

nlohmann::json ProcessedStreamsSerializer::to_json(const ProcessedStreams &object) const {
  auto json = nlohmann::json();

  for (const auto &[key, stream] : object) {
    auto single_object = nlohmann::json::object();
    single_object[STREAM_FIELD_NAME] = stream_settings_serializer_.to_json(stream.stream_settings);
    single_object[ANALYTICS_FIELD_NAME] = stream_analytics_settings_serializer_.to_json(stream.analytic_settings);
    json[key] = single_object;
  }

  return json;
}
}
