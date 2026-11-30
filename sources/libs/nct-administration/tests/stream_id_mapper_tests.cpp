#include <gtest/gtest.h>
#include "nct_administration/stream_id_mapper.hpp"
#include "nct_core/exceptions.hpp"

namespace nct::adm {

class StreamIDResolverTests : public testing::Test {
 protected:
  const UUID TEST_UUID_1 = "464dc055-a7e7-42b8-a9d0-6f3953f6dfc5";
  const UUID TEST_UUID_2 = "f1acbb5e-124a-4735-8b9b-fa0040de536f";
};

TEST_F(StreamIDResolverTests, CheckRegisteringValid) {
//  given:
  auto resolver = StreamIDResolver();

//  when:
  resolver.register_stream(TEST_UUID_1, 1);
  resolver.register_stream(TEST_UUID_2, 2);

//  then:
  EXPECT_EQ(resolver.get(TEST_UUID_1), 1);
  EXPECT_EQ(resolver.get(TEST_UUID_2), 2);

  EXPECT_EQ(resolver.get(1), TEST_UUID_1);
  EXPECT_EQ(resolver.get(2), TEST_UUID_2);
}

TEST_F(StreamIDResolverTests, CheckAttemtResolvingInvalid) {
//  given:
  auto resolver = StreamIDResolver();

//  when:
  resolver.register_stream(TEST_UUID_1, 1);

//  then:
  EXPECT_THROW(auto v = resolver.get(TEST_UUID_2), StreamNotFoundError);
  EXPECT_THROW(auto v = resolver.get(2), StreamNotFoundError);
}

TEST_F(StreamIDResolverTests, CheckAddingTheSameStreamTwice) {
//  given:
  auto resolver = StreamIDResolver();

//  when:
  resolver.register_stream(TEST_UUID_1, 1);

//  then:
  EXPECT_THROW(resolver.register_stream(TEST_UUID_1, 1), StreamAlreadyRegisteredError);
  EXPECT_THROW(resolver.register_stream(TEST_UUID_1, 2), StreamAlreadyRegisteredError);
  EXPECT_THROW(resolver.register_stream(TEST_UUID_2, 1), StreamAlreadyRegisteredError);
}

TEST_F(StreamIDResolverTests, CheckRemovingStreamByUUID) {
//  given:
  auto resolver = StreamIDResolver();
  resolver.register_stream(TEST_UUID_1, 1);

//  when:
  resolver.unregister_stream(TEST_UUID_1);

//  then:
  EXPECT_THROW(auto v = resolver.get(TEST_UUID_1), StreamNotFoundError);
  EXPECT_THROW(auto v = resolver.get(1), StreamNotFoundError);
}

TEST_F(StreamIDResolverTests, CheckRemovingStreamByID) {
//  given:
  auto resolver = StreamIDResolver();
  resolver.register_stream(TEST_UUID_1, 1);

//  when:
  resolver.unregister_stream(1);

//  then:
  EXPECT_THROW(auto v = resolver.get(TEST_UUID_1), StreamNotFoundError);
  EXPECT_THROW(auto v = resolver.get(1), StreamNotFoundError);
}

TEST_F(StreamIDResolverTests, CheckRemovingStreamInvalidThrows) {
//  given:
  auto resolver = StreamIDResolver();
  resolver.register_stream(TEST_UUID_1, 1);

//  then:
  EXPECT_THROW(resolver.unregister_stream(11), StreamNotFoundError);
  EXPECT_THROW(resolver.unregister_stream(TEST_UUID_2), StreamNotFoundError);
}

TEST_F(StreamIDResolverTests, CheckIDCanBeReassigned) {
//  given:
  auto resolver = StreamIDResolver();
  resolver.register_stream(TEST_UUID_1, 1);
  resolver.unregister_stream(1);

// when:
  resolver.register_stream(TEST_UUID_2, 1);

//  then:
  EXPECT_EQ(resolver.get(1), TEST_UUID_2);
  EXPECT_EQ(resolver.get(TEST_UUID_2), 1);
}

TEST_F(StreamIDResolverTests, CheckUUIDCanBeReassigned) {
//  given:
  auto resolver = StreamIDResolver();
  resolver.register_stream(TEST_UUID_1, 1);
  resolver.unregister_stream(TEST_UUID_1);

// when:
  resolver.register_stream(TEST_UUID_1, 2);

//  then:
  EXPECT_EQ(resolver.get(2), TEST_UUID_1);
  EXPECT_EQ(resolver.get(TEST_UUID_1), 2);
}
}
