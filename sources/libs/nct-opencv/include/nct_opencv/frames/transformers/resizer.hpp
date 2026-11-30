#pragma once
#include <nct_core/frames/transformers/resizer.hpp>

namespace nct::frames::opencv {

class StraightforwardResizer : public IResizer {
 public:
  GeometryTransformerPtr resize(const AFrame &src, AFrame &dst, Interpolation interpolation) const override;
};

class MaintainAspectRatioResizer : public IResizer {
 public:
  GeometryTransformerPtr resize(const AFrame &src, AFrame &dst, Interpolation interpolation) const override;
private:
    AbsoluteBox calculate_content_placement(const AFrame &src, AFrame &dst) const;
};

class MaintainAspectRatioBottomRightPadResizer: public IResizer {
public:
    GeometryTransformerPtr resize(const AFrame &src, AFrame &dst, Interpolation interpolation) const override;

private:
    static AbsoluteBox calculate_content_placement(const AFrame &src, AFrame &dst) ;
};

}