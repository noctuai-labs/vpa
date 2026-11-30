#include "nct_core/log.hpp"
#include <nct_core/utils/env.hpp>

#include "default_logger.hpp"

namespace nct {

std::string Log::app_name_ = "vpa";

std::unique_ptr<ILogger> nct::LoggerBuilder::build(const std::string& app_name) {
  return std::make_unique<DefaultLogger>(app_name);
}

void Log::trace(const std::string &message) {
  get_internal_logger().trace(message);
}

void Log::trace(const std::string_view &tag, const std::string &message) {
  trace(fmt::format("[{}] {}", tag, message));
}

void Log::debug(const std::string &message) {
  get_internal_logger().debug(message);
}

void Log::debug(const std::string_view &tag, const std::string &message) {
  debug(fmt::format("[{}] {}", tag, message));
}

void Log::info(const std::string &message) {
  get_internal_logger().info(message);
}

void Log::info(const std::string_view &tag, const std::string &message) {
  info(fmt::format("[{}] {}", tag, message));
}

void Log::warn(const std::string &message) {
  get_internal_logger().warn(message);
}

void Log::warn(const std::string_view &tag, const std::string &message) {
  warn(fmt::format("[{}] {}", tag, message));
}

void Log::error(const std::string &message) {
  get_internal_logger().error(message);
}

void Log::error(const std::string_view &tag, const std::string &message) {
  error(fmt::format("[{}] {}", tag, message));
}

void Log::critical(const std::string &message) {
  get_internal_logger().critical(message);
}

void Log::critical(const std::string_view &tag, const std::string &message) {
  critical(fmt::format("[{}] {}", tag, message));
}

ILogger &Log::get_internal_logger() {
  static auto logger = LoggerBuilder::build(app_name_);

  return *logger;
}

void Log::disable() {
  get_internal_logger().set_level(0);
}

void Log::set_level(int level) {
  get_internal_logger().set_level(level);
}

void Log::set_app_name(const std::string &app_name) {
  app_name_ = app_name;
}

}