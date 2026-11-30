#pragma once

#include <nct_core/batch_buffer.hpp>

namespace nct::communication {

class BatchTotalLatencyHandler {
 public:
  BatchTotalLatencyHandler() = default;
  void operator()(const IBatchBuffer &batch_buffer);
};
}