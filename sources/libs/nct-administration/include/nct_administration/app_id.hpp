#pragma once
#include "nct_core/utils/uuid.hpp"

namespace nct::adm {

class AppIDProvider {
 public:
  AppIDProvider();

  [[nodiscard]] const UUID &get() const;
  void override(const UUID &uuid);
 private:
  UUID uuid_;
};
}