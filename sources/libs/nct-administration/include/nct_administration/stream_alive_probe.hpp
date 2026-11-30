#pragma once

#include <nct_core/batch_buffer.hpp>
#include "nct_administration/context.hpp"

namespace nct::adm {

class StreamAliveProbe {
 public:
  StreamAliveProbe();
  void operator()(const IBatchBuffer &batch_buffer);

 private:
  adm::Context &adm_context_;
};
}