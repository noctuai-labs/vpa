#include "nct_sec/app_io.hpp"
#include "nct_sec/encrypt.hpp"
#include "nct_sec/blob_scrambler.hpp"

#include "scramble_order.hpp"
#include <nct_core/utils/filesystem.hpp>

namespace nct::sec {


Blob AppIO::encrypt(const Blob& secret, const Blob &plain_data) {
  auto config = AESConfig(
      BlobScrambler::descramble(secret, SCRAMBLE_ORDER),
      N_ITERS
  );
  return AES256::encrypt(plain_data, config);
}

Blob AppIO::decrypt(const Blob& secret, const Blob &encrypted_data) {
  auto config = AESConfig(
      BlobScrambler::descramble(secret, SCRAMBLE_ORDER),
      N_ITERS
  );

  return AES256::decrypt(encrypted_data, config);
}

}