#include "program_options.hpp"

#include <nct_core/log.hpp>
#include <nct_core/utils/filesystem.hpp>
#include <nct_sec/app_io.hpp>

#include <fmt/format.h>


namespace nct {
void encrypt_file(const Blob& input, const Blob& secret, const std::string& output) {
  Log::warn(fmt::format("Be aware that this app wont remove the plaintext file. "
                        "You should take care of the plain file by your own. Ciphertext will be written to: {}", output));

  auto encrypted_blob = sec::AppIO::encrypt(secret, input);
  Filesystem::save_binary(encrypted_blob, output);
}

void decrypt_file(const Blob& input, const Blob& secret, const std::string& output) {
  Log::warn(fmt::format("Decrypting the file, plaintext will be written to: {}", output));

  auto plain_blob = sec::AppIO::decrypt(secret, input);
  Filesystem::save_binary(plain_blob, output);
}

int main(int argc, char **argv) {
  Log::set_app_name("nct_encrypt");

  auto options = ProgramOptions(argc, argv);
  if (!options.parse()) {
    quick_exit(EXIT_FAILURE);
  }

  try {
    auto input_blob = Filesystem::read_binary(options.input);
    auto secret_blob = Filesystem::read_binary(options.secret);
    if(options.mode == "encrypt") {
      encrypt_file(input_blob, secret_blob, options.output);
    } else if (options.mode == "decrypt") {
      decrypt_file(input_blob, secret_blob, options.output);
    } else {
      Log::error("Invalid mode, expected one of 'encrypt' or 'decrypt'");
      return EXIT_FAILURE;
    }
  } catch (const FileNotExist& error) {
    Log::error(fmt::format("File: [{}] does not exit.", error.path));
    return EXIT_FAILURE;
  }

  Log::info("DONE.");

  return 0;
}
}

int main(int argc, char **argv) {
  nct::main(argc, argv);
}