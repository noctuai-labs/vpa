#include <nct_core/frames/transformers/mosaicer.hpp>
#include "nct_opencv/frames/frames.hpp"
#include "nct_opencv/frames/transformers/resizer.hpp"
#include <nct_core/geometry/primitives.hpp>
#include <boost/bimap.hpp>

namespace nct::frames::opencv {

class Mosaicer : public IMosaicer {
 public:
  explicit Mosaicer(int frames_count, const Resolution &frames_resolution, const Resolution &grid_size,
                    std::unique_ptr<IResizer> &&resizer, std::unique_ptr<IMosaicArranger> &&arranger);

  MosaicResult mosaic_batch(const IBatchedFrames &insets, const std::vector<ml::ObjectID> object_ids) override;
  ml::ObjectID get_object_id_from_point(uint32_t frame_idx, AbsolutePoint point) const override;
  AbsolutePoint translate_object_point(ml::ObjectID object_id, const AbsolutePoint &point) const override;

 private:
  std::unique_ptr<IMosaicArranger> arranger_;
  std::unique_ptr<IResizer> resizer_;
  frames::opencv::BatchedFrames frames_;
  MosaicFrameGrid frames_grid;

  boost::bimap<ml::ObjectID, CellIndex> objects_in_cells_;
  InsetPlacement inset_placement_;
};

}