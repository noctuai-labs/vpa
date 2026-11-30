//
// Created by mkuprowski on 09.09.22.
//

#pragma once
#include "nct_core/frames/frames.hpp"

namespace nct::frames::transformers {

class IColorTransformer {
 public:
  virtual ~IColorTransformer() = default;

  virtual void to_grayscale(const IBatchedFrames &src,IBatchedFrames &dst) = 0;
  virtual void expand_grayscale_to_rgb(const IBatchedFrames& src, IBatchedFrames& dst) = 0;
};

}