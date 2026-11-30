#pragma once
#include <nct_communication/analytics.hpp>
#include <nct_core/utils/uuid.hpp>
#include <nct_administration/context.hpp>

namespace nct::communication {

class AnalyticRequestHandler {
 public:
  AnalyticRequestHandler();

  void operator()(const AnalyticRequest& request);

 private:
  adm::Context &adm_context_;

  void handle_start_request(const AnalyticRequest& request);
  void handle_update_request(const AnalyticRequest& request);
  void handle_stop_request(const AnalyticRequest& request);
};
}