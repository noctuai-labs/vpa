#pragma once

#include <nct_core/batch_buffer.hpp>
#include <nct_administration/context.hpp>

namespace nct::communication {

class TelemetryPublisher {
 public:
  TelemetryPublisher();
  void operator()(const IBatchBuffer &batch_buffer);

 private:
  adm::Context &adm_context_;
};
}