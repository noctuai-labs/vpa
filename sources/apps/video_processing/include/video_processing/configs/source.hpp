#pragma once
#include <vector>
#include <string>
#include <nct_core/utils/uuid.hpp>
#include <nct_core/stream.hpp>
#include <nct_settings/analytics.hpp>

namespace nct {

struct ProcessedStream {
  StreamSettings stream_settings;
  settings::StreamAnalytics analytic_settings;
};

using ProcessedStreams = std::map<UUID, ProcessedStream, std::less<>>;

class ProcessedStreamsSerializer : public Serializer<ProcessedStreams> {
 public:
  ProcessedStreams from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const ProcessedStreams &object) const override;

 private:
  StreamSettingsSerializer stream_settings_serializer_;
  settings::StreamAnalyticsSerializer stream_analytics_settings_serializer_;
};

}