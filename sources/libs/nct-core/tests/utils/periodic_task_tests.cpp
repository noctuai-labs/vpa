#include <gtest/gtest.h>
#include <nct_core/utils/periodic_task.hpp>

namespace nct {

using datetime::Timestamp;

constexpr auto INTERVAL_MS = 100;
constexpr auto TIMING_TOLERANCE_MS = 15;

class TestTaskWorkload : public IPeriodicTaskWorkload {
 public:
  explicit TestTaskWorkload(int max_call_counter = 1) : max_call_counter(max_call_counter) {}

  [[nodiscard]] std::future<bool> is_finished() {
    return finished_promise.get_future();
  }

  [[nodiscard]] Timestamp get_last_callback_timestamp() {
    return last_timestamp;
  }

  [[nodiscard]] int get_call_counter() {
    return call_counter;
  }

  bool tick(Timestamp timestamp) override {
    call_counter++;
    last_timestamp = timestamp;
    if (call_counter >= max_call_counter) {
      finished_promise.set_value(true);
      return false;
    }

    return true;
  }

 private:
  int call_counter = 0;
  int max_call_counter = 1;
  Timestamp last_timestamp;
  std::promise<bool> finished_promise;
};

class PeriodicTaskTests : public ::testing::Test {
 public:
  void SetUp() {
     auto warmup_timestamp = datetime::now();

    EXPECT_NE(warmup_timestamp, datetime::from_unix_timestamp_ms(0));
  }
};

TEST_F(PeriodicTaskTests, CheckIfCallbackWasFired) {
//given:
  auto workload = std::make_shared<TestTaskWorkload>(1);
  auto task_runner = PeriodicTask(workload, INTERVAL_MS);

//when:
  auto finished = workload->is_finished();
  task_runner.start();


//then:
  finished.wait();
  task_runner.stop();
  EXPECT_EQ(1, workload->get_call_counter());
}

TEST_F(PeriodicTaskTests, CheckIfCallbackWasFiredMultipleTimes) {
  //given:
  auto workload = std::make_shared<TestTaskWorkload>(10);
  auto task_runner = PeriodicTask(workload, INTERVAL_MS);

//when:
  auto finished = workload->is_finished();
  task_runner.start();


//then:
  finished.wait();
  task_runner.stop();
  EXPECT_EQ(10, workload->get_call_counter());
}

TEST_F(PeriodicTaskTests, CheckFirstTimeout) {
  // given:
  auto workload = std::make_shared<TestTaskWorkload>(1);
  auto task_runner = PeriodicTask(workload, INTERVAL_MS);

  // when:
  auto finished = workload->is_finished();
  Timestamp start_timestamp = datetime::now();

  task_runner.start();


  // then:
  finished.wait();
  task_runner.stop();

  auto last_call_timestamp = workload->get_last_callback_timestamp();
  auto upper_bound = start_timestamp + datetime::Milliseconds(INTERVAL_MS + TIMING_TOLERANCE_MS);
  auto lower_bound = start_timestamp + datetime::Milliseconds(INTERVAL_MS - TIMING_TOLERANCE_MS);

  EXPECT_LE(last_call_timestamp, upper_bound);
  EXPECT_GE(last_call_timestamp, lower_bound);

  EXPECT_EQ(1, workload->get_call_counter());
}

}