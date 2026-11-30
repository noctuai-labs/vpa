#pragma once
#include "nct_core/frames/frames.hpp"
#include <memory>

namespace nct::frames {

using BoxesToExtract = std::vector<AbsoluteBox>;

class IExtractor {
 public:
  virtual ~IExtractor() = default;

  /*This method will extract a new frames batch consisting of many differently sized crops from initial frame */
  virtual std::unique_ptr<IBatchedFrames> extract_regions(const AFrame &source_frame,
                                                          const BoxesToExtract &boxes_to_extract) = 0;

  virtual std::unique_ptr<IBatchedFrames> extract_regions(const IBatchedFrames &source_batch,
                                                          const std::vector<BoxesToExtract> &regions_to_extract) = 0;
};

}