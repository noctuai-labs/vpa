#pragma once

#include <vector>
#include <string>
#include <cstdint>

namespace nct {

using Blob = std::vector<uint8_t>;

class Base64 {
 public:
  static Blob encode(const Blob& plain);
  static Blob decode(const Blob& encoded);
};

class BlobHelper {
 public:
  static Blob to_blob(const std::string& content);
  static Blob gen_random(size_t size);
};

}