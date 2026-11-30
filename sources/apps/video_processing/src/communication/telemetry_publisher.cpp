#include "video_processing/communication/telemetry_publisher.hpp"
#include <nct_communication/broker.hpp>
#include <nct_communication/telemetry.hpp>
#include <nct_administration/pipeline_manager.hpp>
#include <nct_administration/context.hpp>
#include "logging.hpp"

#include <nct_communication/telemetry_builder.hpp>

namespace nct::communication {

TelemetryPublisher::TelemetryPublisher() : adm_context_(adm::Context::get_instance()) {}

void TelemetryPublisher::operator()(const IBatchBuffer &batch_buffer) {
  Log::trace(LOG_TAG, "TelemetryPublisher::operator()");

  const auto &settings_manager = adm_context_.settings_manager;
  const auto &batch_meta = batch_buffer.read_meta();
  auto &app_broker = AppBroker::get_instance();

  for (const auto &[stream_id, frame_meta] : batch_meta) {
    if (!frame_meta.telemetry.empty()) {
      auto telemetry = ml::Telemetry{stream_id, adm_context_.app_id_provider.get(), frame_meta.timestamp,
                                     frame_meta.telemetry, frame_meta.original_resolution};

      app_broker.publish(telemetry);
    }
  }
}

}