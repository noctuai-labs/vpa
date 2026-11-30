#include "nct_core/utils/periodic_task.hpp"
#include "nct_core/log.hpp"
#include <fmt/format.h>

namespace nct {
using boost::asio::deadline_timer;

PeriodicTask::PeriodicTask(std::shared_ptr<IPeriodicTaskWorkload> workload, int interval_milliseconds) :
    workload(std::move(workload)),
    interval_milliseconds(interval_milliseconds) {
}

PeriodicTask::~PeriodicTask() {
  this->io_service.stop();
  if (worker_thread.joinable()) {
    worker_thread.join();
  }
}

void PeriodicTask::start() {
  if (!running.load()) {
    running = true;
    worker_thread = std::thread([this]() {
      deadline_timer timer(io_service, boost::posix_time::milliseconds(this->interval_milliseconds));
      timer.async_wait([&timer, this](const boost::system::error_code &) {
        try {
          this->timer_tick(timer);
        } catch (const std::exception &err) {
          Log::error("Timer", fmt::format("Failed to execute task: {}", err.what()));
        }
      });
      this->io_service.run();
    });
  }
}

void PeriodicTask::stop() {
  running = false;
  this->io_service.stop();
}

void PeriodicTask::timer_tick(deadline_timer &timer) {
  auto timestamp = datetime::now();

  try {
    auto do_continue = workload->tick(timestamp);

    if (do_continue) {
      timer.expires_at(timer.expires_at() + boost::posix_time::milliseconds(interval_milliseconds));
      timer.async_wait([&timer, this](const boost::system::error_code &) {
        try {
          this->timer_tick(timer);
        } catch (const std::exception &err) {
          Log::error("Timer", fmt::format("Failed to execute task: {}", err.what()));
          abort();
        }
      });
    }
  } catch (const std::exception &err) {
    Log::error("Timer", fmt::format("Failed to execute task: {}", err.what()));
    abort();
  }
}

}