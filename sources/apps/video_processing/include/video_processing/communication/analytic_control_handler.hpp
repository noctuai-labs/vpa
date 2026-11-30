#pragma once
#include <nct_communication/analytics.hpp>
#include <nct_core/utils/uuid.hpp>
#include <nct_administration/context.hpp>

namespace nct::communication {

class AnalyticControlHandler {
 public:
  AnalyticControlHandler();

  void operator()(const AnalyticControl& analytic_control) const;

 private:
  adm::Context& adm_context_;
};
}