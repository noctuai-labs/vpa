#pragma once
#include <nct_core/time.hpp>
#include <nvdsmeta.h>

namespace nct::deepstream {

class TimestampRetriever {
 public:
  [[nodiscard]] static datetime::Timestamp read(const NvDsFrameMeta& frame_meta);
};

}