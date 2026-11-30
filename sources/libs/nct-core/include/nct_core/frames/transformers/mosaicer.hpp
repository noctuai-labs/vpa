#pragma once
#include "nct_core/frames/frames.hpp"
#include "nct_core/frames/transformers/coord_transformers.hpp"
#include "nct_core/ml/common/detected_object.hpp"
#include <memory>

namespace nct::frames {

struct MosaicResult {
  IBatchedFrames &frames;
  int num_filled;
};

class IMosaicer {
 public:
  virtual ~IMosaicer() = default;

  [[nodiscard]] virtual MosaicResult mosaic_batch(const IBatchedFrames &insets,
                                                  const std::vector<ml::ObjectID> object_ids) = 0;

  [[nodiscard]] virtual ml::ObjectID get_object_id_from_point(uint32_t frame_idx, AbsolutePoint point) const = 0;
  [[nodiscard]] virtual AbsolutePoint translate_object_point(ml::ObjectID object_id,
                                                             const AbsolutePoint &point) const = 0;
};

class CellIndex {
 public:
  explicit CellIndex(uint32_t frame_idx, uint32_t row, uint32_t col);

  uint32_t frame_idx;
  uint32_t row;
  uint32_t col;

  bool operator<(const CellIndex &other) const;
  bool operator==(const CellIndex &rhs) const;
  bool operator!=(const CellIndex &rhs) const;
};

struct Cell {
  AbsoluteBox roi;
  std::shared_ptr<AFrame> roi_frame;
  std::unique_ptr<AGeometryTransformer> coord_transformer;
};

struct InsetPlacement {
  uint32_t filled_frames;
  std::vector<CellIndex> placements;
};

class IMosaicArranger {
 public:
  virtual ~IMosaicArranger() = default;
  [[nodiscard]] virtual InsetPlacement place_objects(const std::vector<ml::ObjectID> &object_ids) = 0;
};

class MosaicFrameGrid {
 public:
  typedef std::vector<Cell> Cells;

  explicit MosaicFrameGrid(IBatchedFrames &mosaic_frames, const Resolution &frame_resolution,
                           const Resolution &mosaic_grid);

  [[nodiscard]] const Cell &get_cell(const CellIndex &) const;
  [[nodiscard]] Cell &get_cell(const CellIndex &);
  [[nodiscard]] CellIndex get_cell_index(int frame_idx, const AbsolutePoint &point) const;

 private:
  Resolution cell_resolution_;
  Resolution mosaic_grid_;
  Cells cells_;

  static Cells create_mosaic_cells(IBatchedFrames &mosaic_frames, const Resolution &frame_resolution,
                                   const Resolution &mosaic_grid);
};

class MosaicArranger : public IMosaicArranger {
 public:
  explicit MosaicArranger(int frames, int mosaic_rows, int mosaic_cols);
  [[nodiscard]] InsetPlacement place_objects(const std::vector<ml::ObjectID> &object_ids) override;

 private:
  int frames_;
  int rows_;
  int cols_;
  int capacity_;
  int frame_capacity;
};

}