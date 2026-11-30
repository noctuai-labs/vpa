#include <gtest/gtest.h>

#include <nct_core/stream.hpp>

namespace nct {

class StreamSettingsValidation : public ::testing::Test {};

TEST_F(StreamSettingsValidation, CheckHasCredentaials) {
  StreamSettings stream;
  stream.uri = "rtsp://uri";
  stream.username = "user";
  stream.password = "passwd";

  EXPECT_TRUE(stream.has_credentials());
}

TEST_F(StreamSettingsValidation, CheckNonSetCredsEmpty) {
  StreamSettings stream;
  stream.uri = "rtsp://uri";

  EXPECT_FALSE(stream.has_credentials());
}

TEST_F(StreamSettingsValidation, CheckBothCredsEmpty) {
  StreamSettings stream;
  stream.uri = "rtsp://uri";
  stream.username = "";
  stream.password = "";

  EXPECT_FALSE(stream.has_credentials());
}

TEST_F(StreamSettingsValidation, CheckOnlyUsernameSet) {
  StreamSettings stream;
  stream.uri = "rtsp://uri";
  stream.username = "user";

  EXPECT_FALSE(stream.has_credentials());
}

TEST_F(StreamSettingsValidation, CheckOnlyPasswdSet) {
  StreamSettings stream;
  stream.uri = "rtsp://uri";
  stream.password = "passwd";

  EXPECT_FALSE(stream.has_credentials());
}

}