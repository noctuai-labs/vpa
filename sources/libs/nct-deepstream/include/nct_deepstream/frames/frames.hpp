#pragma once

#include <nct_core/frames/frames.hpp>
#include <nct_opencv/frames/frames.hpp>
#include <memory>
#include <nvbufsurface.h>
#include <nvdsmeta.h>
#include "surface_buffer.hpp"
#include "nct_core/utils/object_pool.hpp"

namespace nct::frames::deepstream {

class BatchedFrames : public IBatchedFrames {
 public:
  explicit BatchedFrames(NvBufSurface *nv_buf_surface, NvDsBatchMeta *nv_ds_batch_meta,
                         ObjectPool<frames::deepstream::SurfaceRGBBuffer> *surface_pool);
  ~BatchedFrames() override;

 private:
  SurfaceBuffer original_surface_buffer;
  SurfaceRGBBuffer *rgb_buffer;
  ObjectPool<frames::deepstream::SurfaceRGBBuffer> *surface_pool_;

  std::unique_ptr<opencv::BatchedFrames> opencv_batched_frames;

 public:
  const AFrame &operator[](int index) const override { return (*opencv_batched_frames)[index]; }

  AFrame &operator[](int index) override { return (*opencv_batched_frames)[index]; }

  const AFrame &operator[](const StreamUUID &uuid) const override { return (*opencv_batched_frames)[uuid]; }

  AFrame &operator[](const StreamUUID &uuid) override { return (*opencv_batched_frames)[uuid]; }

  [[nodiscard]] std::vector<buffer::Description> get_buffer_descriptions() const override {
    return opencv_batched_frames->get_buffer_descriptions();
  }

  std::unique_ptr<IBatchedFrames> get_chunk(int begin_idx, int end_idx) const override {
    return opencv_batched_frames->get_chunk(begin_idx, end_idx);
  }

  [[nodiscard]] size_t get_frame_count() const override { return opencv_batched_frames->get_frame_count(); }

  void add_frame(const AFrame &frame) override { opencv_batched_frames->add_frame(frame); }

  void save_to_files(const std::string &prefix, const int quality) const override {
    opencv_batched_frames->save_to_files(prefix, quality);
  }

  std::unique_ptr<IBatchedFrames> clone() const override { return opencv_batched_frames->clone(); }

  std::unique_ptr<IBatchedFrames> filter(const std::set<UUID, std::less<>> &streams) override {
    return opencv_batched_frames->filter(streams);
  }
};
}