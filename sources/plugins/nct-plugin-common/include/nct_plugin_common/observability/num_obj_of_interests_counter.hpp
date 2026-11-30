#pragma once
#include <map>
#include <nct_core/utils/uuid.hpp>
#include "nct_communication/broker.hpp"

namespace nct::observability {

class NumObjectsOfInterestsCounter {
 public:
  NumObjectsOfInterestsCounter();
  void set_count(const UUID& stream_id, uint32_t num_objects_in_stream);
  uint32_t count_total() const;

 private:
  std::map<UUID, uint32_t> cached_;
  communication::BrokerConnection broker_connection_;

  void on_source_status_changed(const communication::SourceStatus source_status);
};
}