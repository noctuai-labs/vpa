#pragma once
#include "message.hpp"
#include <nct_core/app_info.hpp>
#include <nct_core/task.hpp>
#include <ostream>
#include <magic_enum.hpp>

namespace nct::communication {

enum class AppState { INITIALIZING, READY };

struct Startup {
  UUID app_uuid;
  int max_streams;
  AppState state;
  Analytics analytics;

  bool operator==(const Startup &rhs) const {
    return std::tie(app_uuid, max_streams, state, analytics) ==
           std::tie(rhs.app_uuid, rhs.max_streams, rhs.state, rhs.analytics);
  }

  bool operator!=(const Startup &rhs) const { return !(rhs == *this); }

  friend std::ostream &operator<<(std::ostream &os, const Startup &startup) {
    os << "appId: " << startup.app_uuid << " max_streams: " << startup.max_streams
       << " state: " << magic_enum::enum_name(startup.state);
    return os;
  }
};

class StartupSerializer : public Serializer<Startup> {
 public:
  Startup from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const Startup &object) const override;

 private:
  AnalyticsSerializer analytics_serializer_;
};

using StartupMessage = Message<Startup>;
using StartupMessageSerializer = MessageSerializer<Startup, StartupSerializer>;

}