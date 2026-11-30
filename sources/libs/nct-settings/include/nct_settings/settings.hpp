#pragma once

#include <nct_core/exceptions.hpp>
#include <memory>
#include <fstream>

namespace nct::settings {

class ConfigError : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

class InvalidConfiguration : public ConfigError {
  using ConfigError::ConfigError;
};

}