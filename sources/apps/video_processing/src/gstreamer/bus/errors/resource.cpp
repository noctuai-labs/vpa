#include "video_processing/gstreamer/bus/errors/resource.hpp"
#include <map>

namespace nct::gstreamer::bus {

static const std::map<int, ResourceErrorCode> &get_resource_error_code_map() {
  static auto error_code_map = std::map<int, ResourceErrorCode>{
      {GST_RESOURCE_ERROR_FAILED, ResourceErrorCode::OTHER},
      {GST_RESOURCE_ERROR_TOO_LAZY, ResourceErrorCode::OTHER},
      {GST_RESOURCE_ERROR_NOT_FOUND, ResourceErrorCode::NOT_FOUND},
      {GST_RESOURCE_ERROR_BUSY, ResourceErrorCode::OTHER},
      {GST_RESOURCE_ERROR_OPEN_READ, ResourceErrorCode::OTHER},
      {GST_RESOURCE_ERROR_OPEN_WRITE, ResourceErrorCode::OTHER},
      {GST_RESOURCE_ERROR_OPEN_READ_WRITE, ResourceErrorCode::OTHER},
      {GST_RESOURCE_ERROR_CLOSE, ResourceErrorCode::OTHER},
      {GST_RESOURCE_ERROR_READ, ResourceErrorCode::OTHER},
      {GST_RESOURCE_ERROR_WRITE, ResourceErrorCode::OTHER},
      {GST_RESOURCE_ERROR_SEEK, ResourceErrorCode::OTHER},
      {GST_RESOURCE_ERROR_SYNC, ResourceErrorCode::OTHER},
      {GST_RESOURCE_ERROR_SETTINGS, ResourceErrorCode::OTHER},
      {GST_RESOURCE_ERROR_NO_SPACE_LEFT, ResourceErrorCode::OTHER},
      {GST_RESOURCE_ERROR_NOT_AUTHORIZED, ResourceErrorCode::NOT_AUTHORIZED},
      {GST_RESOURCE_ERROR_NUM_ERRORS, ResourceErrorCode::OTHER},
  };

  return error_code_map;
}

static ResourceErrorCode get_resource_error_code(int error_code) {
  const auto &resource_error_mapping = get_resource_error_code_map();

  auto resource_error_it = resource_error_mapping.find(error_code);
  if (resource_error_it == resource_error_mapping.end()) {
    throw MessageParsingError(
        "Could not match the error code[" + std::to_string(error_code) + "] to known category");
  } else {
    return resource_error_it->second;
  }
}

ResourceError::ResourceError(const ErrorMessage &error) :
    error_code(get_resource_error_code(error.get_code())) {

}

}