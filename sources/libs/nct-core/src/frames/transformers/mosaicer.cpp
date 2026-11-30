#include "nct_core/frames/transformers/mosaicer.hpp"

namespace nct::frames {

MosaicFrameGrid::MosaicFrameGrid(IBatchedFrames &mosaic_frames, const Resolution &frame_resolution,
                                 const Resolution &mosaic_grid)
    : cell_resolution_(
          Resolution(frame_resolution.width / mosaic_grid.width, frame_resolution.height / mosaic_grid.height)),
      mosaic_grid_(mosaic_grid),
      cells_(create_mosaic_cells(mosaic_frames, frame_resolution, mosaic_grid)) {}

Cell &MosaicFrameGrid::get_cell(const CellIndex &cell_index) {
  return cells_[cell_index.frame_idx * mosaic_grid_.width * mosaic_grid_.height + cell_index.row * mosaic_grid_.width +
                cell_index.col];
}

const Cell &MosaicFrameGrid::get_cell(const CellIndex &cell_index) const {
  return cells_[cell_index.frame_idx * mosaic_grid_.width * mosaic_grid_.height + cell_index.row * mosaic_grid_.width +
                cell_index.col];
}

CellIndex MosaicFrameGrid::get_cell_index(int frame_idx, const AbsolutePoint &point) const {
  auto col = point.x / cell_resolution_.width;
  auto row = point.y / cell_resolution_.height;

  return CellIndex(frame_idx, row, col);
}

MosaicFrameGrid::Cells MosaicFrameGrid::create_mosaic_cells(IBatchedFrames &mosaic_frames,
                                                            const Resolution &frame_resolution,
                                                            const Resolution &mosaic_grid) {
  auto cell_resolution =
      Resolution(frame_resolution.width / mosaic_grid.width, frame_resolution.height / mosaic_grid.height);

  auto batch_size = mosaic_frames.get_frame_count();
  auto rows = mosaic_grid.height;
  auto cols = mosaic_grid.width;
  auto cells_in_frame = rows * cols;
  auto cell_count = batch_size * rows * cols;

  auto cells = MosaicFrameGrid::Cells();
  cells.reserve(cell_count);

  for (auto cell_idx = 0; cell_idx < cell_count; cell_idx++) {
    auto frame_idx = cell_idx / cells_in_frame;
    auto row = (cell_idx % cells_in_frame) / cols;
    auto col = cell_idx % cols;

    auto cell_box = AbsoluteBox(cell_resolution.width * col, cell_resolution.height * row,
                                cell_resolution.width * (col + 1), cell_resolution.height * (row + 1));

    cells.push_back(Cell{cell_box, mosaic_frames[frame_idx].subframe(cell_box), nullptr});
  }

  return cells;
}

MosaicArranger::MosaicArranger(int frames, int mosaic_rows, int mosaic_cols)
    : frames_(frames),
      rows_(mosaic_rows),
      cols_(mosaic_cols),
      capacity_(frames_ * rows_ * cols_),
      frame_capacity(rows_ * cols_) {}

InsetPlacement MosaicArranger::place_objects(const std::vector<ml::ObjectID> &object_ids) {
  auto objects_count = object_ids.size();
  if (objects_count > capacity_) {
    throw InvalidArgument("Mosaic capacity is lower than number of objects to place");
  }

  auto cell_indices = std::vector<CellIndex>();
  cell_indices.reserve(objects_count);

  if (object_ids.size() == 0) {
    return InsetPlacement{
        0,
        cell_indices,
    };
  }

  uint32_t frame_idx = 0;
  for (auto object_idx = 0; object_idx < objects_count; object_idx++) {
    frame_idx = object_idx / frame_capacity;
    uint32_t in_frame_position = object_idx % frame_capacity;
    uint32_t row_idx = in_frame_position / rows_;
    uint32_t col_idx = in_frame_position % cols_;

    cell_indices.push_back(CellIndex{frame_idx, row_idx, col_idx});
  }

  return InsetPlacement{frame_idx + 1, cell_indices};
}

bool CellIndex::operator<(const CellIndex &other) const {
  if (other.frame_idx > frame_idx) return true;
  if (other.frame_idx < frame_idx) return false;

  if (other.row > row) return true;
  if (other.row < row) return false;

  return other.col > col;
}

bool CellIndex::operator==(const CellIndex &rhs) const {
  return frame_idx == rhs.frame_idx && row == rhs.row && col == rhs.col;
}

bool CellIndex::operator!=(const CellIndex &rhs) const { return !(rhs == *this); }

CellIndex::CellIndex(uint32_t frame_idx, uint32_t row, uint32_t col) : frame_idx(frame_idx), row(row), col(col) {}

}