#include "nct_core/plugin/buffer_processing_policy.hpp"

namespace nct {

bool SequenceBufferProcessingPolicy::should_process_current_buffer() const {
  return (processing_interval == 0) ? true : (current_buffer_no % processing_interval == 0);
}

void SequenceBufferProcessingPolicy::next(const datetime::Timestamp&) {
  current_buffer_no++;
}

bool ProcessEveryBufferPolicy::should_process_current_buffer() const {
  return true;
}

void ProcessEveryBufferPolicy::next(const datetime::Timestamp &) {
  // No action needed in this context.
}

}

