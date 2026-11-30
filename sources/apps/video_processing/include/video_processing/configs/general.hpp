#pragma once
#include "nct_core/geometry/primitives.hpp"

namespace nct {

/**
 * Represents the general pipeline settings.
 * Stores the parameters, that are core to the pipeline.
 * Those settings impacts the common and core elements.
 */
struct GeneralPipelineConfig {
  /**
   * Just number of inputs.
   */
  int max_num_sources;

  /**
   * A flag indicating whether the sources are live (ex. streams from cameras)
   * or the input is offline (running pipeline on a file).
   */
  bool are_inputs_alive = false;

  /**
   * The resolution of the frames to which all the streams will be converted to.
   * In order for batch processing to work, all the streams need to be resized
   * to common resolution. Ex if we're processing 4k and 2k streams we need to
   * specify common resolution (doesnt need to be one of the streams, in this
   * case we also can choose 720p)
   */
  Resolution processing_resolution = Resolution(1920, 1080);
};

}