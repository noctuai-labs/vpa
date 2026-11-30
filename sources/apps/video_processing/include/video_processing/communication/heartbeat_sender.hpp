#pragma once
#include <string>
#include <nct_core/utils/periodic_task.hpp>
#include <nct_communication/broker.hpp>
#include <nct_administration/context.hpp>

namespace nct {

class HeartbeatInformer {
 public:
  explicit HeartbeatInformer(int interval_ms);
  ~HeartbeatInformer();

 private:
  class SendHeartbeatMessage : public IPeriodicTaskWorkload {
   public:
    explicit SendHeartbeatMessage();

    bool tick(datetime::Timestamp timestamp) override;

   private:
    adm::Context& adm_context_;
    communication::AppBroker &broker_;
  };

  PeriodicTask heartbeat_task_;
};

}