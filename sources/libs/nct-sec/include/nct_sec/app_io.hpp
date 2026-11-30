#pragma once
#include <nct_core/binary.hpp>

namespace nct::sec {

class AppIO {
 public:
  static Blob encrypt(const Blob& secret, const Blob& plain_data);
  static Blob decrypt(const Blob& secret, const Blob& encrypted_data);
};

}