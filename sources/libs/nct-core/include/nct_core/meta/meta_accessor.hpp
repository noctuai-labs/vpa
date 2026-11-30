#pragma once
#include "batch_meta.hpp"
#include <gst/gst.h>

namespace nct::ml::meta {

class IMetaAccessor {
 public:
  virtual ~IMetaAccessor() = default;
  [[nodiscard]] virtual BatchMeta read() const = 0;
  virtual void update(const BatchMeta &to_merge) = 0;
};
}