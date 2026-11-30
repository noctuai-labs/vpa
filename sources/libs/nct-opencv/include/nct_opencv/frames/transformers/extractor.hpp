#pragma once
#include <nct_core/frames/transformers/extractor.hpp>

namespace nct::frames::opencv {

class Extractor : public IExtractor {
 public:

  std::unique_ptr<IBatchedFrames> extract_regions(const AFrame &source_frame,
                                                  const BoxesToExtract &boxes_to_extract) override;

  std::unique_ptr<IBatchedFrames> extract_regions(const IBatchedFrames &source_batch,
                                                  const std::vector<BoxesToExtract> &regions_to_extract) override;

};

}