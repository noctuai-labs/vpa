#pragma once
#include <string>

namespace nct {
class PackingHelper {
 public:
  [[nodiscard]] static std::string get_model_abs_path(const std::string &model_rel_path);

  [[nodiscard]] static std::string get_model_conf_abs_path(const std::string &model_conf_rel_path);

  [[nodiscard]] static std::string get_plugin_conf_abs_path(const std::string &plugin_conf_rel_path);

  static std::string model_abs_dir;
  static std::string model_config_abs_dir;
  static std::string plugin_conf_abs_dir;
};

}