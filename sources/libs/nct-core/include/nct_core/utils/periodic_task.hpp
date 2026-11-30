#pragma once
#include <memory>
#include "nct_core/time.hpp"
#include <atomic>
#include <thread>
#include <boost/asio.hpp>

namespace nct {

class IPeriodicTaskWorkload {
 public:
  virtual ~IPeriodicTaskWorkload() = default;
  /**
   *
   * @return Boolean indicating if task should be further continued or stopped.
   */
  virtual bool tick(datetime::Timestamp timestamp) = 0;
};

class PeriodicTask {
 public:
  explicit PeriodicTask(std::shared_ptr<IPeriodicTaskWorkload> workload, int interval_milliseconds);
  ~PeriodicTask();

  void start();
  void stop();
 private:
  int interval_milliseconds;
  std::shared_ptr<IPeriodicTaskWorkload> workload;

  std::atomic<bool> running = false;
  std::thread worker_thread;

  void timer_tick(boost::asio::deadline_timer &timer);
  boost::asio::io_service io_service;
};

}