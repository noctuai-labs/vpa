#include "nct_administration/stream_reconnector.hpp"
#include "nct_administration/context.hpp"
#include "logging.hpp"

#include <set>

namespace nct::adm {

void StreamReconnector::operator()(const communication::StreamStatus &stream_status) {
  static std::set to_reset_statuses{StreamState::CONNECTION_LOST, StreamState::NOT_FOUND};
  if (to_reset_statuses.contains(stream_status.status)) {
    const auto &stream_id = stream_status.stream_uuid;
    auto &adm_ctx = Context::get_instance();

    adm_ctx.pipeline_manager.reset_stream(stream_id);
  }
}
}