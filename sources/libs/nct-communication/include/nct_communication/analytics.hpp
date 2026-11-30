#pragma once
#include "message.hpp"
#include <nct_core/utils/uuid.hpp>
#include <nct_core/task.hpp>
#include <nct_core/stream.hpp>
#include <nct_settings/analytics.hpp>

#include <optional>
#include <ostream>

#include <magic_enum.hpp>

// Deprecated API
namespace nct::communication {

enum class AnalyticAction { START, STOP, UPDATE };

class InvalidRequest : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

struct AnalyticRequest {
  AnalyticAction action;
  UUID stream_uuid;
  Analytics tasks;
  std::optional<UUID> app_uuid;
  std::optional<StreamSettings> stream;
  std::optional<settings::StreamAnalytics> settings;

  bool operator==(const AnalyticRequest &rhs) const {
    return action == rhs.action && stream_uuid == rhs.stream_uuid && app_uuid == rhs.app_uuid && stream == rhs.stream &&
           tasks == rhs.tasks && settings == rhs.settings;
  }

  bool operator!=(const AnalyticRequest &rhs) const { return !(rhs == *this); }

  friend std::ostream &operator<<(std::ostream &os, const AnalyticRequest &request) {
    os << "action: " << magic_enum::enum_name(request.action) << " stream_id: " << request.stream_uuid
       << " tasks: " << request.tasks;
    if (request.stream) {
      os << "stream: [" << *request.stream << "]";
    }
    os << " settings: "
       << "n/a";
    return os;
  }
};

class AnalyticRequestSerializer : public Serializer<AnalyticRequest> {
 public:
  AnalyticRequest from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const AnalyticRequest &object) const override;

 private:
  AnalyticsSerializer analytics_serializer_;
  StreamSettingsSerializer stream_settings_serializer_;
  settings::StreamAnalyticsSerializer stream_analytics_settings_serialzier_;
};

using AnalyticRequestMessage = Message<AnalyticRequest>;
using AnalyticRequestMessageSerializer = MessageSerializer<AnalyticRequest, AnalyticRequestSerializer>;
}