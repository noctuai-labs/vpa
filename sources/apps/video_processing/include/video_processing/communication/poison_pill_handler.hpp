#pragma once

#include <string>
#include <nct_communication/poison_pill.hpp>
#include <nct_administration/context.hpp>

namespace nct::communication {

class PoisonPillHandler {
 public:
  explicit PoisonPillHandler() : adm_context_(adm::Context::get_instance()) {}

  void operator()(const PoisonPill &poison_pill) const;
 private:
  adm::Context &adm_context_;
};

}