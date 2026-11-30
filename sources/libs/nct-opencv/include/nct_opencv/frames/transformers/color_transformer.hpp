//
// Created by mkuprowski on 09.09.22.
//
#include <nct_core/frames/transformers/color_transformer.hpp>

namespace nct::frames::transformers::opencv {
class ColorTransformer : IColorTransformer{
 public:
  ColorTransformer() = default;

  void to_grayscale(const IBatchedFrames &src,IBatchedFrames &dst) override;
  void to_grayscale_in_place(IBatchedFrames& in_out_frames);
  void expand_grayscale_to_rgb(const IBatchedFrames& src, IBatchedFrames& dst) override;
};
}