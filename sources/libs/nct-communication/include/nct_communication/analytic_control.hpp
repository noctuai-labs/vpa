#pragma once

#include "message.hpp"
#include <nct_core/utils/uuid.hpp>
#include <nct_core/task.hpp>
#include <nct_core/stream.hpp>
#include <nct_settings/analytics.hpp>

#include <optional>
#include <ostream>

namespace nct::communication {

struct AnalyticControl {
  UUID request_id;
  UUID app_id;
  settings::AnalyzedStreams streams;

  bool operator==(const AnalyticControl &rhs) const {
    return std::tie(request_id, app_id, streams) == std::tie(rhs.request_id, rhs.app_id, rhs.streams);
  }

  bool operator!=(const AnalyticControl &rhs) const { return !(rhs == *this); }

  friend std::ostream &operator<<(std::ostream &os, const AnalyticControl &control) {
    os << "app_id: " << control.app_id << "request_id: " << control.request_id;
    return os;
  }
};

class AnalyticControlSerializer : public Serializer<AnalyticControl> {
 public:
  AnalyticControl from_json(const nlohmann::json &json) const;
  nlohmann::json to_json(const AnalyticControl &object) const;

 private:
  settings::AnalyzedStreamsSerializer analyzed_streams_serializer_;
};

using AnalyticControlMessage = Message<AnalyticControl>;
using AnalyticControlMessageSerializer = MessageSerializer<AnalyticControl, AnalyticControlSerializer>;
}