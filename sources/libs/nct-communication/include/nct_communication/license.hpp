#pragma once

#include "message.hpp"
#include <nct_core/app_info.hpp>
#include <nct_core/task.hpp>
#include <functional>
#include <ostream>

namespace nct::communication {

struct LicenseRequest {
  UUID app_id;
  UUID request_id;

  bool operator==(const LicenseRequest& rhs) const {
    return std::tie(app_id, request_id) == std::tie(rhs.app_id, rhs.request_id);
  }

  bool operator!=(const LicenseRequest& rhs) const { return !(*this == rhs); }

  friend std::ostream& operator<<(std::ostream& os, const LicenseRequest& request) {
    os << "app_id: " << request.app_id << " request_id: " << request.request_id;
    return os;
  }
};

class LicenseRequestSerializer : public Serializer<LicenseRequest> {
 public:
  LicenseRequest from_json(const nlohmann::json& json) const override;
  nlohmann::json to_json(const LicenseRequest& object) const override;
};

using LicenseRequestMessage = Message<LicenseRequest>;
using LicenseRequestMessageSerializer = MessageSerializer<LicenseRequest, LicenseRequestSerializer>;

struct LicenseResponse {
  UUID app_id;
  UUID request_id;
  Analytics enabled_analytics;

  bool operator==(const LicenseResponse& rhs) const {
    return std::tie(app_id, request_id, enabled_analytics) ==
           std::tie(rhs.app_id, rhs.request_id, rhs.enabled_analytics);
  }

  bool operator!=(const LicenseResponse& rhs) const { return !(rhs == *this); }

  friend std::ostream& operator<<(std::ostream& os, const LicenseResponse& response) {
    os << "app_id: " << response.app_id << " request_id: " << response.request_id
       << " enabled_analytics: " << response.enabled_analytics;
    return os;
  }
};

class LicenseResponseSerializer : public Serializer<LicenseResponse> {
 public:
  LicenseResponse from_json(const nlohmann::json& json) const override;
  nlohmann::json to_json(const LicenseResponse& object) const override;

 private:
  AnalyticsSerializer analytics_serializer_;
};

using LicenseResponseMessage = Message<LicenseResponse>;
using LicenseResponseMessageSerializer = MessageSerializer<LicenseResponse, LicenseResponseSerializer>;

}