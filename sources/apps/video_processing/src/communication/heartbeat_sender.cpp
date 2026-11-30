#include "video_processing/communication/heartbeat_sender.hpp"
#include <nct_administration/pipeline_manager.hpp>
#include <nct_core/log.hpp>
#include <fmt/format.h>
#include <fmt/ostream.h>

namespace nct {

HeartbeatInformer::HeartbeatInformer(int interval_ms)
    : heartbeat_task_(std::make_unique<SendHeartbeatMessage>(), interval_ms) {
  heartbeat_task_.start();
}

HeartbeatInformer::~HeartbeatInformer() { heartbeat_task_.stop(); }

HeartbeatInformer::SendHeartbeatMessage::SendHeartbeatMessage()
    : adm_context_(adm::Context::get_instance()), broker_(communication::AppBroker::get_instance()) {}

bool HeartbeatInformer::SendHeartbeatMessage::tick(datetime::Timestamp timestamp) {
  using namespace nct::communication;

  const auto &enabled_analytics = adm_context_.settings_manager.enabled_analytics();
  Log::debug("Heartbeat", fmt::format("Current analytics: \n{}", enabled_analytics));

  broker_.publish(Heartbeat{adm_context_.app_id_provider.get(), enabled_analytics});

  return true;
}

}