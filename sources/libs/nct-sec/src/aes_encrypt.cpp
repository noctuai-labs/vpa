#include "nct_sec/encrypt.hpp"
#include "logging.hpp"

#include <openssl/evp.h>
#include <openssl/aes.h>

namespace nct::sec {

// OpenSSL context
struct EvpCtx {
  EVP_CIPHER_CTX *e_ctx;
  EVP_CIPHER_CTX *d_ctx;

  EvpCtx() {
    e_ctx = EVP_CIPHER_CTX_new();
    d_ctx = EVP_CIPHER_CTX_new();
  }

  ~EvpCtx() {
    EVP_CIPHER_CTX_free(e_ctx);
    EVP_CIPHER_CTX_free(d_ctx);
  }
};

// Based on the github: https://gist.github.com/yfzm/84c69cab571bf900187e53a8ce527e5b
EvpCtx AES256Init(const AESConfig &config) {
  EvpCtx context;

  unsigned char key[64], iv[32];

  if (!PKCS5_PBKDF2_HMAC((char *) config.secret.data(),
                         config.secret.size(),
                         nullptr, 0,
                         config.n_rounds,
                         EVP_sha256(),
                         64, key)) {
    Log::error(LOG_TAG, "Failed to derive the encryption key.");
  }

  if (!PKCS5_PBKDF2_HMAC((char *) key, 64,
                         nullptr, 0,
                         config.n_rounds,
                         EVP_sha256(),
                         32, iv)) {
    Log::error(LOG_TAG, "Failed to derive the encryption key.");
  }

  EVP_CIPHER_CTX_init(context.e_ctx);
  EVP_EncryptInit_ex(context.e_ctx, EVP_aes_256_cbc(), NULL, key, iv);
  EVP_CIPHER_CTX_init(context.d_ctx);
  EVP_DecryptInit_ex(context.d_ctx, EVP_aes_256_cbc(), NULL, key, iv);

  return context;
}

Blob encrypt_aes(const Blob &plain, EvpCtx &context) {
  int c_len = plain.size() + AES_BLOCK_SIZE,
      f_len = 0;

  Blob ciphertext(c_len);
  int len = plain.size() + 1;

  EVP_EncryptInit_ex(context.e_ctx, NULL, NULL, NULL, NULL);
  EVP_EncryptUpdate(context.e_ctx, ciphertext.data(), &c_len, plain.data(), len);

  EVP_EncryptFinal_ex(context.e_ctx, ciphertext.data() + c_len, &f_len);
  len = c_len + f_len;
  Log::trace(LOG_TAG,
             fmt::format("Encrypted blob of size: {} bytes into ciphertext of {} bytes", plain.size(), len));

  return Blob(ciphertext.begin(), ciphertext.begin() + len);
}

Blob decrypt_aes(const Blob &encrypted, EvpCtx &context) {
  int p_len = encrypted.size(), f_len = 0;
  Blob plaintext(p_len);

  EVP_DecryptInit_ex(context.d_ctx, NULL, NULL, NULL, NULL);
  EVP_DecryptUpdate(context.d_ctx, plaintext.data(), &p_len, encrypted.data(), encrypted.size());
  EVP_DecryptFinal_ex(context.d_ctx, plaintext.data() + p_len, &f_len);

  auto len = p_len + f_len - 1;
  Log::trace(LOG_TAG,
             fmt::format("Decrypted ciphertext of size: {} bytes into blob of {} bytes", encrypted.size(), len));

  return Blob(plaintext.begin(), plaintext.begin() + len);
}

Blob AES256::encrypt(const Blob &plain, const AESConfig &config) {
  auto context = AES256Init(config);
  return encrypt_aes(plain, context);
}

Blob AES256::decrypt(const Blob &encrypted, const AESConfig &config) {
  auto context = AES256Init(config);
  return decrypt_aes(encrypted, context);
}
}