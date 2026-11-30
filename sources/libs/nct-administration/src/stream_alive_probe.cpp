#include "nct_administration/stream_alive_probe.hpp"
#include "logging.hpp"

namespace nct::adm {

StreamAliveProbe::StreamAliveProbe() : adm_context_(adm::Context::get_instance()) {}

void StreamAliveProbe::operator()(const IBatchBuffer &batch_buffer) {
  Log::trace(LOG_TAG, "StreamAliveProbe::operator()");

  const auto &batch_meta = batch_buffer.read_meta();
  auto &supervisor = adm_context_.stream_supervisor;

  for (const auto &[stream_id, _] : batch_meta) {
    supervisor.ping_alive(stream_id);
  }
}
}