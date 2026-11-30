#include "nct_deepstream/batch_buffer.hpp"

#include "nvdsmeta.h"

#include <nct_core/log.hpp>
#include <nct_deepstream/frames/frames.hpp>
#include <nct_administration/context.hpp>

#include <nct_core/utils/env.hpp>
#include <fmt/format.h>

namespace nct {

using frames::deepstream::BatchedFrames;

constexpr std::string_view LOG_TAG = "DeepstreamBatchBuffer";
const Resolution PROCESSING_RESOLUTION(EnvProvider::get("VPA_PROCESSING_RESOLUTION", "1920x1080"));

DeepstreamBatchBuffer::DeepstreamBatchBuffer(GstBuffer *buffer,
                                             ObjectPool<frames::deepstream::SurfaceRGBBuffer> *surface_pool)
    : GstBatchBuffer(buffer),
      nvds_batch_meta(gst_buffer_get_nvds_batch_meta(buffer)),
      meta_accessor_(adm::Context::get_instance().stream_id_resolver, nvds_batch_meta),
      surface_pool_(surface_pool),
      if_creation_timestamp_set{false} {
  nv_buf_surface = reinterpret_cast<NvBufSurface *>(buffer_map_info.data);

  batch_size = static_cast<int>(nv_buf_surface->numFilled);

  if (nvds_batch_meta == nullptr) {
    throw InvalidBufferError("Could not read Deepstream batch metadata - received null");
  }

  if (batch_size == 0) {
    throw InvalidBufferError("Cannot read Deepstream Batch buffer without any frames. Got buffer with Batch Size = 0");
  }

  if (nvds_batch_meta->num_frames_in_batch != batch_size) {
    throw InvalidBufferError("GstBuffer does not match its metadata");
  }
}

uint32_t DeepstreamBatchBuffer::get_batch_size() const { return batch_size; }

std::shared_ptr<frames::IBatchedFrames> DeepstreamBatchBuffer::get_frames() {
  Log::debug(LOG_TAG, fmt::format("Retrieving the frames from the buffer"));

  ensure_metadata_loaded();

  if (metadata_->frames) {
    return metadata_->frames;
  }

  if (surface_pool_ == nullptr) {
    throw NoctuaiError("Oh, snap. Buffer needs to have surfaces provided");  // TODO: Error handling
  }

  auto frames = std::make_shared<BatchedFrames>(nv_buf_surface, nvds_batch_meta, surface_pool_);
  metadata_->frames = frames;
  merge_meta(*metadata_);

  return frames;
}

void DeepstreamBatchBuffer::merge_meta(const ml::meta::BatchMeta &to_merge) { meta_accessor_.update(to_merge); }

ml::meta::BatchMeta DeepstreamBatchBuffer::read_meta() const {
  ensure_metadata_loaded();
  return metadata_.value();
}

void DeepstreamBatchBuffer::ensure_metadata_loaded() const {
  if (!metadata_ || if_creation_timestamp_set) {
    metadata_ = meta_accessor_.read();
    if_creation_timestamp_set = false;
  }
}

void DeepstreamBatchBuffer::set_creation_timestamp() {
  meta_accessor_.set_creation_timestamp();
  if_creation_timestamp_set = true;
}

std::unique_ptr<IBatchBuffer> DeepstreamBufferFactory::create(GstBuffer *inbuf) {
  return std::make_unique<DeepstreamBatchBuffer>(inbuf, &surface_pool_);
}

class SurfaceCreatorFunctor {
  int max_batch_size = 40;
  Resolution processing_resolution{PROCESSING_RESOLUTION};

 public:
  std::unique_ptr<frames::deepstream::SurfaceRGBBuffer> operator()() {
    return frames::deepstream::SurfaceRGBBuffer::create(max_batch_size, processing_resolution);
  }
};

DeepstreamBufferFactory::DeepstreamBufferFactory() : surface_pool_(SurfaceCreatorFunctor(), 1) {}
}