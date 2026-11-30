#pragma once

#include "message.hpp"
#include <nct_core/utils/uuid.hpp>
#include <optional>
#include <ostream>

#include <magic_enum.hpp>

namespace nct::communication {

enum class AnalyticControlProcessingStatus { OK, CannotChangeStreamSource, InvalidAnalyticsRequested };

class AnalyticControlProcessingStatusSerializer : public Serializer<AnalyticControlProcessingStatus> {
 public:
  AnalyticControlProcessingStatus from_json(const nlohmann::json &json) const;
  nlohmann::json to_json(const AnalyticControlProcessingStatus &object) const;
};

struct AnalyticControlResponse {
  UUID request_id;
  UUID app_id;
  AnalyticControlProcessingStatus status;
  std::optional<std::string> details;

  bool operator==(const AnalyticControlResponse &rhs) const {
    return std::tie(request_id, app_id, status, details) ==
           std::tie(rhs.request_id, rhs.app_id, rhs.status, rhs.details);
  }

  bool operator!=(const AnalyticControlResponse &rhs) const { return !(rhs == *this); }

  friend std::ostream &operator<<(std::ostream &os, const AnalyticControlResponse &response) {
    os << "request_uuid: " << response.request_id << " app_id: " << response.app_id
       << " status: " << magic_enum::enum_name(response.status);
    return os;
  }
};

class AnalyticControlResponseSerializer : public Serializer<AnalyticControlResponse> {
 public:
  AnalyticControlResponse from_json(const nlohmann::json &json) const;
  nlohmann::json to_json(const AnalyticControlResponse &object) const;

 private:
  AnalyticControlProcessingStatusSerializer analytic_control_processing_status_serializer_;
};

using AnalyticControlResponseMessage = Message<AnalyticControlResponse>;
using AnalyticControlResponseMessageSerializer =
    MessageSerializer<AnalyticControlResponse, AnalyticControlResponseSerializer>;

}