#pragma once
#include "message.hpp"
#include <nct_core/app_info.hpp>
#include <functional>
#include <ostream>

namespace nct::communication {

struct PoisonPill {
  UUID app_uuid;

  bool operator==(const PoisonPill &rhs) const { return app_uuid == rhs.app_uuid; }
  bool operator!=(const PoisonPill &rhs) const { return !(rhs == *this); }

  friend std::ostream &operator<<(std::ostream &os, const PoisonPill &pill) {
    os << "app_id: " << pill.app_uuid;
    return os;
  }
};

class PoisonPillSerializer : public Serializer<PoisonPill> {
 public:
  PoisonPill from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const PoisonPill &object) const override;
};

using PoisonPillMessage = Message<PoisonPill>;
using PoisonPillMessageSerializer = MessageSerializer<PoisonPill, PoisonPillSerializer>;
}