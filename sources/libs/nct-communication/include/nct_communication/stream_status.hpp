#pragma once
#include "message.hpp"
#include <nct_core/utils/uuid.hpp>
#include <nct_core/camera_info.hpp>
#include <nct_core/stream.hpp>
#include <magic_enum.hpp>
#include <ostream>

namespace nct::communication {

enum class SourceState { Added, Removed, Reset };

struct SourceStatus {
  UUID stream_id;
  StreamID gst_stream_id;
  SourceState state;
  datetime::Timestamp timestamp = datetime::now();

  bool operator==(const SourceStatus &rhs) const {
    return stream_id == rhs.stream_id && gst_stream_id == rhs.gst_stream_id && state == rhs.state &&
           timestamp == rhs.timestamp;
  }

  bool operator!=(const SourceStatus &rhs) const { return !(rhs == *this); }

  friend std::ostream &operator<<(std::ostream &os, const SourceStatus &status_) {
    os << "stream_id: " << status_.stream_id << ", gst_stream_id: " << status_.gst_stream_id
       << ", state: " << magic_enum::enum_name(status_.state)
       << ", timestamp: " << datetime::to_string(status_.timestamp);

    return os;
  }
};

struct StreamStatus {
  UUID stream_uuid;
  UUID app_id;
  StreamState status;

  bool operator==(const StreamStatus &rhs) const {
    return std::tie(stream_uuid, app_id, status) == std::tie(rhs.stream_uuid, rhs.app_id, rhs.status);
  }

  bool operator!=(const StreamStatus &rhs) const { return !(rhs == *this); }

  friend std::ostream &operator<<(std::ostream &os, const StreamStatus &stream_status) {
    os << "stream_id: " << stream_status.stream_uuid << " app_id: " << stream_status.app_id
       << " status: " << magic_enum::enum_name(stream_status.status);
    return os;
  }
};

class StreamStatusSerializer : public Serializer<StreamStatus> {
 public:
  StreamStatus from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const StreamStatus &object) const override;

 private:
  StreamStateSerializer stream_state_serializer_;
};

using StreamStatusMessage = Message<StreamStatus>;
using StreamStatusMessageSerializer = MessageSerializer<StreamStatus, StreamStatusSerializer>;
}