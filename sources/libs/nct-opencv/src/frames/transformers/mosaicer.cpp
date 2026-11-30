#include "nct_opencv/frames/transformers/mosaicer.hpp"

namespace nct::frames::opencv {

ml::ObjectID Mosaicer::get_object_id_from_point(uint32_t frame_idx, AbsolutePoint point) const {
  auto cell_idx = frames_grid.get_cell_index(frame_idx, point);

  auto it = objects_in_cells_.right.find(cell_idx);
  if (it == objects_in_cells_.right.end()) {
    throw InvalidArgument("No object was placed at given point");
  }

  return it->second;
}

MosaicResult Mosaicer::mosaic_batch(const IBatchedFrames &insets, const std::vector<ml::ObjectID> object_ids) {
  if (insets.get_frame_count() != object_ids.size()) {
    throw InvalidArgument("Object IDs and inset frames must be the same length");
  }

  objects_in_cells_.clear();
  const auto objects_count = object_ids.size();
  inset_placement_ = arranger_->place_objects(object_ids);

  for (auto object_idx = 0; object_idx < objects_count; object_idx++) {
    const auto &inset_frame = insets[object_idx];
    const auto destination_cell_idx = inset_placement_.placements[object_idx];
    auto &cell = frames_grid.get_cell(destination_cell_idx);

    cell.coord_transformer = resizer_->resize(inset_frame, *cell.roi_frame, Interpolation::BILINEAR);

    using bm_val = boost::bimap<ml::ObjectID, CellIndex>::left_map::value_type;
    objects_in_cells_.left.insert(bm_val(object_ids[object_idx], destination_cell_idx));
  }

  return MosaicResult{frames_, static_cast<int>(inset_placement_.filled_frames)};
}

AbsolutePoint Mosaicer::translate_object_point(ml::ObjectID object_id, const AbsolutePoint &point) const {
  auto it = objects_in_cells_.left.find(object_id);

  if (it == objects_in_cells_.left.end()) {
    throw InvalidArgument("Object ID is not present in the mosaic");
  }

  auto &cell_idx = it->second;
  auto &cell = frames_grid.get_cell(cell_idx);
  return cell.coord_transformer->to_original(AbsolutePoint(point.x - cell.roi.x1, point.y - cell.roi.y1));
}

Mosaicer::Mosaicer(int frames_count, const Resolution &frames_resolution, const Resolution &grid_size,
                   std::unique_ptr<IResizer> &&resizer, std::unique_ptr<IMosaicArranger> &&arranger)
    : arranger_(std::move(arranger)),
      resizer_(std::move(resizer)),
      frames_(frames::opencv::BatchedFrames(frames_count, frames_resolution, frames::buffer::PixelType::UINT8_RGB)),
      frames_grid(frames_, frames_resolution, grid_size) {}

}
