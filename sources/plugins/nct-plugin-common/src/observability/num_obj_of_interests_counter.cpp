#include "nct_plugin_common/observability/num_obj_of_interests_counter.hpp"
#include <numeric>
#include "../logging.hpp"
#include <magic_enum.hpp>

namespace nct::observability {

NumObjectsOfInterestsCounter::NumObjectsOfInterestsCounter() {
  broker_connection_ = communication::AppBroker::get_instance().on_source_status_changed(
      [this](const communication::SourceStatus& msg) { on_source_status_changed(msg); });
}

void NumObjectsOfInterestsCounter::on_source_status_changed(const communication::SourceStatus source_status) {
  using communication::SourceState;
  Log::debug("NumObjCounter",
             fmt::format("Source status changed signal: {}", magic_enum::enum_name(source_status.state)));
  const auto& stream_id = source_status.stream_id;
  switch (source_status.state) {
    case SourceState::Added:
      cached_[stream_id] = 0;
      break;
    case SourceState::Removed:
      cached_.erase(stream_id);
      break;
    case SourceState::Reset:
      break;
  }
}

uint32_t NumObjectsOfInterestsCounter::count_total() const {
  return std::accumulate(cached_.begin(), cached_.end(), 0,
                         [](const auto previous, const auto& current_pair) { return previous + current_pair.second; });
}

void NumObjectsOfInterestsCounter::set_count(const UUID& stream_id, uint32_t num_objects_in_stream) {
  cached_[stream_id] = num_objects_in_stream;
}

}