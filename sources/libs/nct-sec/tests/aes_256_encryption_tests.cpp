#include <gtest/gtest.h>

#include <nct_sec/encrypt.hpp>
#include <nct_core/utils/filesystem.hpp>
#include <nct_core/tests/assets.hpp>

namespace nct::sec {

struct StringCheck {
  std::string passphrase;
  std::string content;
  int num_attempt = 5;
};

class AES256EncryptionTest : public testing::TestWithParam<StringCheck> {
 public:
  test::AssetPathResolver path_resolver_;
};

struct RandomBytesCheck {
  size_t key_len = 256;
  size_t binary_len = 1024; // 1 KB
};

class AES256EncryptionTestRandomData : public testing::TestWithParam<RandomBytesCheck> {

};

TEST_P(AES256EncryptionTest, EncryptDecrypt) {
  auto test_param = GetParam();
  auto enc_config = AESConfig(BlobHelper::to_blob(test_param.passphrase), test_param.num_attempt);
  auto dec_config = AESConfig(BlobHelper::to_blob(test_param.passphrase), test_param.num_attempt);

  auto plaintext = BlobHelper::to_blob(test_param.content);
  auto encrypted = AES256::encrypt(plaintext, enc_config);
  auto decrypted = AES256::decrypt(encrypted, dec_config);

  EXPECT_EQ(plaintext, decrypted);
}

TEST_P(AES256EncryptionTestRandomData, EncryptDecrypt) {
  auto test_param = GetParam();

  auto passphrase = BlobHelper::gen_random(test_param.key_len);
  auto content = BlobHelper::gen_random(test_param.binary_len);

  auto enc_config = AESConfig(Blob(passphrase));
  auto dec_config = AESConfig(Blob(passphrase));

  auto encrypted = AES256::encrypt(content, enc_config);
  auto decrypted = AES256::decrypt(encrypted, dec_config);

  EXPECT_EQ(content, decrypted);
}

INSTANTIATE_TEST_SUITE_P(AES256EncryptionTest,
                         AES256EncryptionTest,
                         ::testing::Values(
                             StringCheck{
                                 "pass1234",
                                 "ASimpleStringToEncrypt"
                             },
                             StringCheck{
                                 "PassphraseThatIsDefinitlyLongerThan32Bytes,containssdsajfidsjigfajsdfijsifjsifjsidjfisfjidjsf",
                                 "ASimpleStringToEncrypt"
                             },
                             StringCheck{
                                 "PassphraseThatIsDefinitlyLongerThan32Bytes,containssdsajfidsjigfajsdfijsifjsifjsidjfisfjidjsf",
                                 "ASimpleStringToEncryptButWithMoreIteratuons",
                                 1000
                             },
                             StringCheck{
                                 "PassphraseThatIsDefinitlyLongerThan32Bytes,containssdsajfidsjigfajsdfijsifjsifjsidjfisfjidjsf",
                                 "ASimpleStringToEncryptButWithZeroIterations",
                                 0
                             }
                         ));

INSTANTIATE_TEST_SUITE_P(AES256EncryptionTestRandomData,
                         AES256EncryptionTestRandomData,
                         ::testing::Values(
                             RandomBytesCheck{
                                 256,
                                 1024
                             },
                             RandomBytesCheck{
                                 1024,
                                 1024 * 1024
                             },
                             RandomBytesCheck{
                                 1024,
                                 100 * 1024 * 1024
                             },
                             RandomBytesCheck{
                                 20,
                                 100 * 1024 * 1024
                             }
                         ));

}