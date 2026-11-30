#pragma once
#include "nct_core/batch_buffer.hpp"

namespace nct {

/**
 * Interface for a connector that will receive all the data
 * that pipeline is able to produce. Including inference results, performance metrics, errors and everything
 * that video processing application is able to produce.
 * It shouldn't be used for passing the video.
 */
class IResultProbe {
 public:
  virtual ~IResultProbe() = default;

  /**
   * Method that should be invoked with every buffer that was processed by the app.
   * @param batch_buffer
   */
  virtual void on_analytics_result(GstBatchBuffer &batch_buffer) = 0;
};

}