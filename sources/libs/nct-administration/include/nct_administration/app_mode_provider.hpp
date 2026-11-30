#pragma once

namespace nct::adm {

enum class AppMode {
  ONLINE,
  OFFLINE
};

class AppModeProvider {
 public:
  [[nodiscard]] AppMode get_app_mode() const {
    return app_mode_;
  }

  void set_app_mode(AppMode app_mode) {
    app_mode_ = app_mode;
  }

 private:
  AppMode app_mode_ = AppMode::ONLINE;
};

}