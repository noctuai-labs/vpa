#pragma once

#include "nct_communication/stream_status.hpp"

namespace nct::adm {

class StreamReconnector {
 public:
  void operator()(const communication::StreamStatus &stream_status);
};

}