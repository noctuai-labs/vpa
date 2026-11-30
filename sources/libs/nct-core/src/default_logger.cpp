#include "default_logger.hpp"
#include "nct_core/time.hpp"
#include "nct_core/utils/env.hpp"

#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_sinks.h>
#include <spdlog/sinks/rotating_file_sink.h>

namespace nct {

void DefaultLogger::trace(const std::string &message) const {
  spdlog::trace(message);
}

void DefaultLogger::debug(const std::string &message) const {
  spdlog::debug(message);
}

void DefaultLogger::info(const std::string &message) const {
  spdlog::info(message);
}

void DefaultLogger::warn(const std::string &message) const {
  spdlog::warn(message);
}

void DefaultLogger::error(const std::string &message) const {
  spdlog::error(message);
}

void DefaultLogger::critical(const std::string &message) const {
  spdlog::critical(message);
}

DefaultLogger::DefaultLogger(const std::string& app_name) {
  std::vector<spdlog::sink_ptr> sinks;
  sinks.push_back(std::make_shared<spdlog::sinks::ansicolor_stdout_sink_mt>());
  sinks.push_back(std::make_shared<spdlog::sinks::rotating_file_sink_mt>(fmt::format("/workspace/logs/{}-{}-pid-{}",
                                                                                     app_name,
                                                                                     datetime::to_string(datetime::now()),
                                                                                     getpid()),
                                                                         max_logfile_size_,
                                                                         max_logfiles_stored_,
                                                                         true));
  logger_ = std::make_shared<spdlog::logger>("name", begin(sinks), end(sinks));
  logger_->set_level(spdlog::level::debug);
  logger_->set_pattern("[%Y-%m-%d %H:%M:%S]%^[%L]%$[%t] %v");
  logger_->flush_on(spdlog::level::info);
  spdlog::register_logger(logger_);
  spdlog::set_default_logger(logger_);
}

void DefaultLogger::set_level(int level) {
  switch (level) {
    case 0: logger_->set_level(spdlog::level::critical);
      break;
    case 1: logger_->set_level(spdlog::level::err);
      break;
    case 2: logger_->set_level(spdlog::level::warn);
      break;
    case 3: logger_->set_level(spdlog::level::info);
      break;
    case 4: logger_->set_level(spdlog::level::debug);
      break;
    case 5: logger_->set_level(spdlog::level::trace);
      break;
    default:
      logger_->set_level(spdlog::level::info);
      break;
  }

}

}