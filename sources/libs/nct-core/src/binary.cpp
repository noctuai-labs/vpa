#include "nct_core/binary.hpp"
#include <nct_core/log.hpp>

#include <openssl/evp.h>
#include <fmt/format.h>

#include <ctime>

namespace nct {

constexpr std::string_view LOG_TAG = "Base64";

Blob Base64::encode(const Blob &plain) {
  const auto pl = 4 * ((plain.size() + 2) / 3);
  auto encoded = Blob(pl + 1); // +1 for the terminating null that EVP_EncodeBlock adds on

  const auto ol = EVP_EncodeBlock(encoded.data(), plain.data(), plain.size());

  if (pl != ol) {
    Log::error(LOG_TAG, fmt::format("Got mismatching sizes during base64 encoding: {} and {}", pl, ol));
  }

  return encoded;
}

Blob Base64::decode(const Blob &encoded) {
  const auto pl = 3 * encoded.size() / 4;
  auto decoded = Blob(pl + 1); // +1 for the terminating null that EVP_DecodeBlock adds on

  const auto ol = EVP_DecodeBlock(decoded.data(), encoded.data(), encoded.size());

  if (pl != ol) {
    Log::error(LOG_TAG, fmt::format("Got mismatching sizes during base64 decoding: {} and {}", pl, ol));
  }

  return decoded;
}

Blob BlobHelper::to_blob(const std::string &content) {
  return Blob(content.begin(), content.end());
}

Blob BlobHelper::gen_random(size_t size) {
  std::srand(unsigned(std::time(nullptr)));
  Blob blob(size);
  std::generate(blob.begin(), blob.end(), std::rand);

  return blob;
}

}