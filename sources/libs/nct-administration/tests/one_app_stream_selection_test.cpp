#include <gtest/gtest.h>

#include <nct_administration/one_app_pipeline_manager.hpp>

namespace nct::adm {

class OneApplicationStreamsSelectionTest : public testing::Test {};

TEST_F(OneApplicationStreamsSelectionTest, CheckAddingForEmpty) {
  //  given:
  OneApplicationStreamSelector selector;
  const OneApplicationStreamsSelection expected{{"stream_1", "stream_2"}, {}, {}};
  //  when:
  const auto result = selector.select({"stream_1", "stream_2"});
  //  then:
  EXPECT_EQ(result, expected);
};

TEST_F(OneApplicationStreamsSelectionTest, CheckRemovingAll) {
  //  given:
  OneApplicationStreamSelector selector;
  selector.update_current({"stream_1", "stream_2"});
  const OneApplicationStreamsSelection expected{{}, {"stream_1", "stream_2"}, {}};
  //  when:
  const auto result = selector.select({});
  //  then:
  EXPECT_EQ(result, expected);
};

TEST_F(OneApplicationStreamsSelectionTest, CheckRemovingSingle) {
  //  given:
  OneApplicationStreamSelector selector;
  selector.update_current({"stream_1", "stream_2"});
  const OneApplicationStreamsSelection expected{{}, {"stream_1"}, {"stream_2"}};
  //  when:
  const auto result = selector.select({"stream_2"});
  //  then:
  EXPECT_EQ(result, expected);
};

TEST_F(OneApplicationStreamsSelectionTest, CheckKeeping) {
  //  given:
  OneApplicationStreamSelector selector;
  selector.update_current({"stream_1", "stream_2"});
  const OneApplicationStreamsSelection expected{{}, {}, {"stream_1", "stream_2"}};
  //  when:
  const auto result = selector.select({"stream_1", "stream_2"});
  //  then:
  EXPECT_EQ(result, expected);
};

TEST_F(OneApplicationStreamsSelectionTest, CheckMix) {
  //  given:
  OneApplicationStreamSelector selector;
  selector.update_current({"to_keep", "to_remove"});
  const OneApplicationStreamsSelection expected{{"to_add"}, {"to_remove"}, {"to_keep"}};
  //  when:
  const auto result = selector.select({"to_add", "to_keep"});
  //  then:
  EXPECT_EQ(result, expected);
};

}