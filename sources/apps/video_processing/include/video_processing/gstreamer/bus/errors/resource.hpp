#pragma once
#include "domain.hpp"
#include "../message.hpp"
#include <gst/gst.h>

namespace nct::gstreamer::bus {

enum class ResourceErrorCode {
  OTHER,
  NOT_AUTHORIZED,
  NOT_FOUND
};

class ResourceError {
 public:
  explicit ResourceError(const ErrorMessage& error);

  const ResourceErrorCode error_code;
};

}