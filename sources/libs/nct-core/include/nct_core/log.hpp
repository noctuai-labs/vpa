#pragma once
#include <string>
#include <vector>
#include <memory>

namespace nct {

class ILogger {
 public:
  virtual ~ILogger() = default;

  virtual void trace(const std::string& message) const = 0;
  virtual void debug(const std::string& message) const = 0;
  virtual void info(const std::string& message) const = 0;
  virtual void warn(const std::string& message) const = 0;
  virtual void error(const std::string& message) const = 0;
  virtual void critical(const std::string& message) const = 0;

  virtual void set_level(int level) = 0;
};

class LoggerBuilder {
 public:
  static std::unique_ptr<ILogger> build(const std::string& app_name);
};

class Log {
 public:
  static void disable();
  static void set_app_name(const std::string& app_name);

  static void set_level(int level);
  static void trace(const std::string& message);
  static void trace(const std::string_view& tag, const std::string& message);

  static void debug(const std::string& message);
  static void debug(const std::string_view& tag, const std::string& message);

  static void info(const std::string& message);
  static void info(const std::string_view& tag, const std::string& message);

  static void warn(const std::string& message);
  static void warn(const std::string_view& tag, const std::string& message);

  static void error(const std::string& message);
  static void error(const std::string_view& tag, const std::string& message);

  static void critical(const std::string& message);
  static void critical(const std::string_view& tag, const std::string& message);
 private:
  static std::string app_name_;
  static ILogger& get_internal_logger();
};

}