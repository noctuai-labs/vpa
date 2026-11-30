#include <gtest/gtest.h>

#include <nct_administration/one_app_pipeline_manager.hpp>

namespace nct::adm {

class OneApplicationStreamsGuarianTest : public testing::Test {};

TEST_F(OneApplicationStreamsGuarianTest, CheckForEmpty) {
  //  given:
  OneApplicationStreamGuardian guardian;
  const std::map<UUID, StreamSettings> input = {};
  const std::map<UUID, StreamSettings> current = {};
  guardian.update_current(current);

  const std::set<UUID> expected = {};
  //  when:
  auto result = guardian.get_streams_with_difference(input);
  //  then:
  EXPECT_EQ(result, expected);
};

TEST_F(OneApplicationStreamsGuarianTest, CheckMatching) {
  //  given:
  OneApplicationStreamGuardian guardian;
  const std::map<UUID, StreamSettings> input = {{"s1", StreamSettings{"rtsp://192.168.1.1"}}};
  const std::map<UUID, StreamSettings> current = {{"s1", StreamSettings{"rtsp://192.168.1.1"}}};
  guardian.update_current(current);

  const std::set<UUID> expected = {};
  //  when:
  auto result = guardian.get_streams_with_difference(input);
  //  then:
  EXPECT_EQ(result, expected);
};

TEST_F(OneApplicationStreamsGuarianTest, CheckNonMatching) {
  //  given:
  OneApplicationStreamGuardian guardian;
  const std::map<UUID, StreamSettings> input = {{"s1", StreamSettings{"rtsp://192.168.1.1"}}};
  const std::map<UUID, StreamSettings> current = {{"s1", StreamSettings{"rtsp://192.168.1.2"}}};
  guardian.update_current(current);

  const std::set<UUID> expected = {"s1"};
  //  when:
  auto result = guardian.get_streams_with_difference(input);
  //  then:
  EXPECT_EQ(result, expected);
};

TEST_F(OneApplicationStreamsGuarianTest, CheckMixed) {
  //  given:
  OneApplicationStreamGuardian guardian;
  const std::map<UUID, StreamSettings> input = {{"s1", StreamSettings{"rtsp://192.168.1.1"}},
                                                {"s2", StreamSettings{"rtsp://192.168.1.2"}}};
  const std::map<UUID, StreamSettings> current = {{"s1", StreamSettings{"rtsp://192.168.1.1"}},
                                                  {"s2", StreamSettings{"rtsp://192.168.1.3"}}};

  guardian.update_current(current);

  const std::set<UUID> expected = {"s2"};
  //  when:
  auto result = guardian.get_streams_with_difference(input);
  //  then:
  EXPECT_EQ(result, expected);
};

TEST_F(OneApplicationStreamsGuarianTest, CheckAddingNew) {
  //  given:
  OneApplicationStreamGuardian guardian;
  const std::map<UUID, StreamSettings> input = {{"s1", StreamSettings{"rtsp://192.168.1.1"}}};
  const std::map<UUID, StreamSettings> current = {};

  guardian.update_current(current);

  const std::set<UUID> expected = {};
  //  when:
  auto result = guardian.get_streams_with_difference(input);
  //  then:
  EXPECT_EQ(result, expected);
};

TEST_F(OneApplicationStreamsGuarianTest, CheckIfRemovingOne) {
  //  given:
  OneApplicationStreamGuardian guardian;
  const std::map<UUID, StreamSettings> input = {};
  const std::map<UUID, StreamSettings> current = {{"s1", StreamSettings{"rtsp://192.168.1.1"}}};

  guardian.update_current(current);

  const std::set<UUID> expected = {};
  //  when:
  auto result = guardian.get_streams_with_difference(input);
  //  then:
  EXPECT_EQ(result, expected);
};
}