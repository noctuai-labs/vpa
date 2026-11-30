#pragma once
#include "nct_core/log.hpp"
#include <spdlog/spdlog.h>
#include <memory>

namespace nct {

class DefaultLogger : public ILogger {
 public:
  explicit DefaultLogger(const std::string& app_name);

  void trace(const std::string &message) const override;
  void debug(const std::string &message) const override;
  void info(const std::string &message) const override;
  void warn(const std::string &message) const override;
  void error(const std::string &message) const override;
  void critical(const std::string &message) const override;

  void set_level(int level) override;
 private:
  static constexpr size_t max_logfile_size_ = 1024*1024*10;
  static constexpr int max_logfiles_stored_ = 3;
  std::shared_ptr<spdlog::logger> logger_;
};

}