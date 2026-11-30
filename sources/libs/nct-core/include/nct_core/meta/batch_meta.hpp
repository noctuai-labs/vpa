#pragma once

#include "frame_meta.hpp"

#include "nct_core/utils/uuid.hpp"
#include "nct_core/time.hpp"
#include "nct_core/exceptions.hpp"
#include "nct_core/camera_info.hpp"
#include "nct_core/frames/frames.hpp"

#include <optional>
#include <memory>
#include <set>
#include <unordered_map>
#include <map>

namespace nct::ml::meta {

class BatchMeta {
 public:
  explicit BatchMeta(std::map<UUID, FrameMeta> &&meta_map, std::shared_ptr<frames::IBatchedFrames> frames = nullptr);

  FrameMeta &operator[](const UUID &stream_id);
  const FrameMeta &operator[](const UUID &stream_id) const;

  void merge(const BatchMeta &rhs);
  BatchMeta create_empty_matching() const;

  void set_creation_timestamp(const datetime::HighResolutionTimestamp &timestamp);
  std::optional<datetime::HighResolutionTimestamp> get_creation_timestamp() const;

  bool operator==(const BatchMeta &rhs) const { return meta_map_ == rhs.meta_map_; }
  bool operator!=(const BatchMeta &rhs) const { return !(*this == rhs); }

  bool contains(const UUID &stream_id) const;
  
  auto begin() { return meta_map_.begin(); }
  auto begin() const { return meta_map_.begin(); }
  auto end() { return meta_map_.end(); }
  auto end() const { return meta_map_.end(); }

  std::shared_ptr<frames::IBatchedFrames> frames;

 private:
  std::map<UUID, FrameMeta> meta_map_;
  std::optional<datetime::HighResolutionTimestamp> creation_timestamp_;
};

class InvalidIDError : public NoctuaiError {
 public:
  explicit InvalidIDError(const UUID &stream_uuid);
};
}