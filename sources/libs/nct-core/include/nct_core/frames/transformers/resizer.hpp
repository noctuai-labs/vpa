#pragma once
#include "nct_core/frames/frames.hpp"
#include "nct_core/frames/transformers/coord_transformers.hpp"

namespace nct::frames {

using GeometryTransformerPtr = std::unique_ptr<AGeometryTransformer>;
using GeometryTransformerPtrVector = std::vector<GeometryTransformerPtr>;

enum class Interpolation {
  BILINEAR,
  NEAREST,
  BICUBIC,
  AREA
};

class IResizer {
 public:
  virtual ~IResizer() = default;
  virtual GeometryTransformerPtr resize(const AFrame& src, AFrame& dst, Interpolation interpolation) const = 0;
  virtual GeometryTransformerPtrVector resize(const IBatchedFrames &src, IBatchedFrames &dst, Interpolation interpolation) const;
};

}