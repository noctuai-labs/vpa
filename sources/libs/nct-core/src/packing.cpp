#include "nct_core/packing.hpp"
#include "nct_core/utils/filesystem.hpp"

namespace nct {

std::string PackingHelper::model_abs_dir = MODEL_BINARY_INSTALL_DIR;
std::string PackingHelper::model_config_abs_dir = MODEL_LIB_CONFIG_INSTALL_DIR;
std::string PackingHelper::plugin_conf_abs_dir = PLUGIN_CONFIG_INSTALL_DIR;

std::string nct::PackingHelper::get_model_abs_path(const std::string &model_rel_path) {
  return Filesystem::path_join(model_abs_dir, model_rel_path);
}

std::string PackingHelper::get_model_conf_abs_path(const std::string &model_conf_rel_path) {
  return Filesystem::path_join(model_config_abs_dir, model_conf_rel_path);
}

std::string PackingHelper::get_plugin_conf_abs_path(const std::string &plugin_conf_rel_path) {
  return Filesystem::path_join(plugin_conf_abs_dir, plugin_conf_rel_path);
}
}