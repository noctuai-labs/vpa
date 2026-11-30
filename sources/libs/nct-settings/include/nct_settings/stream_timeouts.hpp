#pragma once
#include "nct_settings/settings.hpp"
#include <nct_core/time.hpp>

namespace nct::settings {

class StreamTimeouts {
 public:
  explicit StreamTimeouts(const datetime::Milliseconds &not_found, const datetime::Milliseconds &connection_lost)
      : not_found(not_found), connection_lost(connection_lost) {}

  datetime::Milliseconds not_found;
  datetime::Milliseconds connection_lost;

  bool operator==(const StreamTimeouts &rhs) const {
    return std::tie(not_found, connection_lost) == std::tie(rhs.not_found, rhs.connection_lost);
  }
  
  bool operator!=(const StreamTimeouts &rhs) const { return !(*this == rhs); }
};

}