#pragma once
#include <memory>
#include <nct_core/batch_buffer.hpp>
#include <nct_core/frames/frames.hpp>
#include <nct_core/utils/gpu_parameters.hpp>
#include <nct_core/utils/object_pool.hpp>
#include <nct_core/plugin/buffer_factory.hpp>

#include "nct_deepstream/frames/surface_buffer.hpp"
#include "nct_deepstream/meta/meta_accessor.hpp"

#include <nvbufsurface.h>

namespace nct {
class DeepstreamBatchBuffer : public GstBatchBuffer {
 public:
  explicit DeepstreamBatchBuffer(GstBuffer *buffer,
                                 ObjectPool<frames::deepstream::SurfaceRGBBuffer> *surface_pool = nullptr);

  [[nodiscard]] uint32_t get_batch_size() const override;
  [[nodiscard]] std::shared_ptr<frames::IBatchedFrames> get_frames() override;

  void merge_meta(const ml::meta::BatchMeta &to_merge) override;
  ml::meta::BatchMeta read_meta() const override;

  void set_creation_timestamp();

 protected:
  NvDsBatchMeta *nvds_batch_meta = nullptr;
  NvBufSurface *nv_buf_surface = nullptr;

 private:
  ml::meta::DeepstreamMetaAccessor meta_accessor_;
  mutable std::optional<ml::meta::BatchMeta> metadata_;

  mutable bool if_creation_timestamp_set;
  int batch_size;
  ObjectPool<frames::deepstream::SurfaceRGBBuffer> *surface_pool_;

  void ensure_metadata_loaded() const;
};

class DeepstreamBufferFactory : public IBufferFactory {
 public:
  explicit DeepstreamBufferFactory();  // TODO: Resolution, batch size
  std::unique_ptr<IBatchBuffer> create(GstBuffer *inbuf) override;

 private:
  ObjectPool<frames::deepstream::SurfaceRGBBuffer> surface_pool_;
};

class InvalidBufferError : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

}