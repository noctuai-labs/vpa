#pragma once
#include <nct_core/binary.hpp>
#include <nct_core/log.hpp>

namespace nct::sec {

struct AESConfig {
  Blob secret;
  int n_rounds;

  AESConfig(Blob &&secret_, int n_rounds_ = 1000) :
      secret(std::move(secret_)), n_rounds(n_rounds_) {
  }
};

class AES256 {
 public:
  static Blob encrypt(const Blob &plain, const AESConfig &config);
  static Blob decrypt(const Blob &encrypted, const AESConfig &config);
};
}