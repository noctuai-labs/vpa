#pragma once
#include <nct_core/utils/uuid.hpp>

#include <nct_communication/broker.hpp>
#include <nct_administration/context.hpp>

namespace nct::communication {

class VideoOutputControlHandler {
 public:
  VideoOutputControlHandler();

  void operator()(const VideoOutputControl& request);

 private:
  adm::Context &adm_context_;
  AppBroker& broker_;

  void handle_stop(const VideoOutputControl& request);
  void handle_start(const VideoOutputControl& request);
};
}
