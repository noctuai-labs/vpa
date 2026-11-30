#include "nct_deepstream/frames/frames.hpp"
#include "nct_deepstream/meta/timestamp_retriever.hpp"
#include "nvbufsurftransform.h"

#include <nct_administration/context.hpp>
#include <nvdsmeta.h>

#include <nct_core/log.hpp>
#include <fmt/format.h>

namespace nct::frames::deepstream {

constexpr std::string_view LOG_TAG = "DeepstreamFrames";

std::vector<buffer::BufferFromStream> create_stream_buffers(const SurfaceRGBBuffer &surface_buffer,
                                                            NvDsBatchMeta *nv_ds_batch_meta) {
  std::vector<buffer::BufferFromStream> buffers;
  const auto &buffer_descriptions = surface_buffer.get_buffer_descriptions();

  static const auto &adm_ctx = adm::Context::get_instance();
  const auto &stream_id_resolver = adm_ctx.stream_id_resolver;

  auto idx = 0;
  for (auto list_el = nv_ds_batch_meta->frame_meta_list; list_el != nullptr; list_el = list_el->next) {
    auto frame_meta = static_cast<NvDsFrameMeta *>(list_el->data);
    auto &stream_id = stream_id_resolver.get(frame_meta->source_id);

    Log::debug(LOG_TAG, fmt::format("Read frame from stream: idx: {}, source_id: {}, uuid: {}", idx,
                                    frame_meta->source_id, stream_id));
    buffers.emplace_back(buffer_descriptions[idx], stream_id, nct::deepstream::TimestampRetriever::read(*frame_meta));
    idx++;
  }

  return buffers;
}

BatchedFrames::BatchedFrames(NvBufSurface *nv_buf_surface, NvDsBatchMeta *nv_ds_batch_meta,
                             ObjectPool<frames::deepstream::SurfaceRGBBuffer> *surface_pool)
    : original_surface_buffer(nv_buf_surface), surface_pool_(surface_pool) {
  if (surface_pool_ == nullptr) {
    throw InvalidArgument("Cannot create frames from empty surface pool");
  }

  rgb_buffer = surface_pool->take();
  original_surface_buffer.transform_into(*rgb_buffer);

  opencv_batched_frames = std::make_unique<opencv::BatchedFrames>(create_stream_buffers(*rgb_buffer, nv_ds_batch_meta));
}

BatchedFrames::~BatchedFrames() {
  surface_pool_->release(rgb_buffer);
  rgb_buffer = nullptr;
}

}