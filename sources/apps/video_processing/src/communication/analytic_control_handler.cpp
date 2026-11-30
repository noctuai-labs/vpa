#include "video_processing/communication/analytic_control_handler.hpp"
#include "logging.hpp"

namespace nct::communication {

AnalyticControlHandler::AnalyticControlHandler() : adm_context_(adm::Context::get_instance()){};

void AnalyticControlHandler::operator()(const AnalyticControl &analytic_control) const {
  const auto &app_id = analytic_control.app_id;
  auto &broker = AppBroker::get_instance();
  Log::info(LOG_TAG, fmt::format("Received analytic control message, app_id: {}, request_uuid:", app_id));

  if (app_id != adm_context_.app_id_provider.get()) {
    Log::info(LOG_TAG,
              fmt::format("Control message is not suited for this instance. Skipping [app_id: {}, in message: {}]",
                          adm_context_.app_id_provider.get(), app_id));
    return;
  }

  try {
    adm_context_.one_application_pipeline_manager.update(analytic_control.streams);

    broker.publish(AnalyticControlResponse{analytic_control.request_id, analytic_control.app_id,
                                           AnalyticControlProcessingStatus::OK});
  } catch (const adm::CannotChangeExistingStreamConnection &exception) {
    broker.publish(AnalyticControlResponse{analytic_control.request_id, analytic_control.app_id,
                                           AnalyticControlProcessingStatus::CannotChangeStreamSource,
                                           exception.what()});
  } catch (const adm::InvalidAnalyticRequested &exception) {
    broker.publish(AnalyticControlResponse{analytic_control.request_id, analytic_control.app_id,
                                           AnalyticControlProcessingStatus::InvalidAnalyticsRequested,
                                           exception.what()});
  }
}

}