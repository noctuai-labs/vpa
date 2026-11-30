#include <gtest/gtest.h>
#include "nct_plugin_common/temporal_state.hpp"

namespace nct {

class TestFilter : public IProcessor<int, int> {
 public:

  void update(const int &val, const datetime::Timestamp &) override {
    smoothed_value += val;
  }
  [[nodiscard]] const int &value() const override {
    return smoothed_value;
  }
 private:
  int smoothed_value = 0;
};

TEST(TestTemporalState, shouldFilterBeCreatedOnFirstCall) {
//  given
  auto timeout = datetime::Seconds(5);
  int object_id = 1;
  int new_value = 15;
  auto state = TemporalState<TestFilter, int, int>(timeout);

//   when
  state.update(object_id, new_value, datetime::now());

//   then
  EXPECT_EQ(state.at(object_id), new_value);
}

TEST(TestTemporalState, shouldFilterBeUpdatedOnMultipleCalls) {
//   given
  auto timeout = datetime::Seconds(5);
  int object_id = 1;
  int new_value = 15;
  auto state = TemporalState<TestFilter, int, int>(timeout);

//   when
  int num_updates = 5;
  int expected_value = new_value + (new_value * num_updates);
  state.update(object_id, new_value, datetime::now());

  for (int i = 0; i < num_updates; i++) {
    state.update(object_id, new_value, datetime::now());
  }

//  then
  EXPECT_EQ(state.at(object_id), expected_value);
}

TEST(TestTemporalState, shouldFilterWithNewObjectIDBeCreated) {
//   given
  auto timeout = datetime::Seconds(5);
  int object_id = 1;
  int new_value = 15;
  int another_id = 2;
  int another_value = 27;
  auto state = TemporalState<TestFilter, int, int>(timeout);

//   when
  state.update(object_id, new_value, datetime::now());
  state.update(another_id, another_value, datetime::now());

//   then
  EXPECT_EQ(state.at(another_id), another_value);
}

TEST(TestTemporalState, shouldStaleFilterBeRemoved) {
//   given
  auto timeout = datetime::Seconds(5);
  int object_id = 1;
  int new_value = 15;
  auto state = TemporalState<TestFilter, int, int>(timeout);

//  when
  auto now = datetime::now();
  auto before = now - datetime::Seconds(10);

  state.update(object_id, new_value, before);
  state.clear_stale(now);

//  then
  EXPECT_THROW(state.at(object_id), std::out_of_range);
}

TEST(TestTemporalState, shouldNonStaleFiltersBePreserved) {
//   given
  auto timeout = datetime::Seconds(10);
  int object_id = 1;
  int new_value = 15;
  auto state = TemporalState<TestFilter, int, int>(timeout);

//  when
  auto now = datetime::now();
  auto before = now - datetime::Seconds(5);

  state.update(object_id, new_value, before);
  state.clear_stale(now);

//  then
  EXPECT_EQ(state.at(object_id), new_value);
}

} // namespace nct