#include "nct_core/plugin/workload.hpp"
#include "logging.hpp"

namespace nct::ml {

void AWorkload::enrich_buffer(IBatchBuffer &batch_buffer) {
  if (drop_analytic_interval_ > 0) {
    if (frame_count_ < drop_analytic_interval_) {
      frame_count_++;
      return;
    }
    frame_count_ = 0;
  }

  {
    std::lock_guard lg(settings_mutex);
    last_metadata = process_buffer(batch_buffer);
  }

  if (last_metadata) {
    batch_buffer.merge_meta(*last_metadata);
  }
}

void AWorkload::init() {
  Log::info(LOG_TAG, fmt::format("Initializing workload: [{}]", name));
  initialize();
}

void AWorkload::on_stream_added(StreamID stream_id) {
  std::lock_guard lg(settings_mutex);
  enabled_streams.emplace(stream_id);
}

void AWorkload::on_stream_removed(StreamID stream_id) {
  std::lock_guard lg(settings_mutex);
  enabled_streams.erase(stream_id);
}

void AWorkload::set_use_tracker(bool use_tracker) { use_tracker_ = use_tracker; }

}