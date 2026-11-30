#pragma once
#include <gst/gst.h>
#include <nct_deepstream/meta/meta_accessor.hpp>

#include <optional>
#include <vector>
#include <fmt/format.h>
#include <gstnvdsmeta.h>

namespace nct::ml::meta {

class TestBufferProvider {
 public:
  static NvDsBatchMeta *create_nvds_meta(const std::vector<uint32_t> &stream_gst_ids,
                                         const std::optional<const std::vector<int>> &frames_numbers = std::nullopt) {
    if (frames_numbers.has_value() && stream_gst_ids.size() != frames_numbers->size()) {
      throw InvalidArgument(
          fmt::format("stream_gst_ids size = {} is not equal to frames_numbers size = {}. Cannot create NvDsBatchMeta",
                      stream_gst_ids.size(), frames_numbers->size()));
    }
    const auto batch_size = stream_gst_ids.size();
    auto batch_meta = nvds_create_batch_meta(batch_size);

    std::size_t frame_idx{0};
    for (const auto &stream_gst_id : stream_gst_ids) {
      auto frame_meta = nvds_acquire_frame_meta_from_pool(batch_meta);
      frame_meta->source_id = stream_gst_id;
      frame_meta->source_frame_width = 1920;
      frame_meta->source_frame_height = 1080;
      if (frames_numbers.has_value()) {
        frame_meta->frame_num = (*frames_numbers)[frame_idx++];
      } else {
        frame_meta->frame_num = -1;
      }
      nvds_add_frame_meta_to_batch(batch_meta, frame_meta);
    }

    return batch_meta;
  }
};
}