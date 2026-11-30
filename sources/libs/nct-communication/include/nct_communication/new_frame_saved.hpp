#pragma once

#include "message.hpp"

#include <nct_core/utils/uuid.hpp>
#include <nct_core/time.hpp>

#include <nct_core/task.hpp>
#include <ostream>

namespace nct::communication {

struct NewFrameSaved {
  UUID stream_id;
  datetime::Timestamp timestamp;
  std::string frame_rel_path;
  std::string meta_rel_path;

  bool operator==(const NewFrameSaved &rhs) const {
    return std::tie(stream_id, timestamp, frame_rel_path, meta_rel_path) ==
           std::tie(rhs.stream_id, rhs.timestamp, rhs.frame_rel_path, rhs.meta_rel_path);
  }

  bool operator!=(const NewFrameSaved &rhs) const { return !(rhs == *this); }

  friend std::ostream &operator<<(std::ostream &os, const NewFrameSaved &saved) {
    os << "stream_id: " << saved.stream_id << ", timestamp: " << datetime::to_string(saved.timestamp)
       << ", frame_rel_path: " << saved.frame_rel_path << ", meta_rel_path: " << saved.meta_rel_path;
    return os;
  }
};

class NewFrameSavedSerializer : public Serializer<NewFrameSaved> {
 public:
  NewFrameSaved from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const NewFrameSaved &object) const override;
};

using NewFrameSavedMessage = Message<NewFrameSaved>;
using NewFrameSavedMessageSerializer = MessageSerializer<NewFrameSaved, NewFrameSavedSerializer>;
}