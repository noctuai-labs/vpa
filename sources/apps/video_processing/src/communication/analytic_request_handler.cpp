#include "video_processing/communication/analytic_request_handler.hpp"
#include "logging.hpp"

namespace nct::communication {

AnalyticRequestHandler::AnalyticRequestHandler() : adm_context_(adm::Context::get_instance()){};

void AnalyticRequestHandler::operator()(const AnalyticRequest &request) {
  switch (request.action) {
    case AnalyticAction::START:
      handle_start_request(request);
      break;
    case AnalyticAction::STOP:
      handle_stop_request(request);
      break;
    case AnalyticAction::UPDATE:
      handle_update_request(request);
      break;
  }
}

void AnalyticRequestHandler::handle_stop_request(const AnalyticRequest &request) {
  const auto &stream_uuid = request.stream_uuid;
  Log::info(LOG_TAG, fmt::format("Received STOP request for stream: {}, analytics: {}", stream_uuid, request.tasks));

  adm_context_.pipeline_manager.disable_analytics(request.stream_uuid, request.tasks);
}

void AnalyticRequestHandler::handle_start_request(const AnalyticRequest &request) {
  const auto &app_id = *request.app_uuid;
  const auto &stream_uuid = request.stream_uuid;
  const auto &stream_settings = *request.stream;
  const auto &analytic_settings = *request.settings;

  Log::info(LOG_TAG,
            fmt::format("Received START request for stream:: [app_id: {}, stream_uuid: {}]", app_id, stream_uuid));

  if (app_id != adm_context_.app_id_provider.get()) {
    Log::info(
        LOG_TAG,
        fmt::format("Stream add message is not suited for this app instance. Skipping [app_id: {}, in message: {}]",
                    adm_context_.app_id_provider.get(), app_id));
    return;
  }

  try {
    adm_context_.pipeline_manager.enable_analytics(stream_uuid, stream_settings, analytic_settings);
  } catch (const adm::AnalyticAlreadyEnabled &already_enabled_err) {
    Log::warn(LOG_TAG, fmt::format("Request to enable analytic on stream: {} was rejected. Reason: {}", stream_uuid,
                                   already_enabled_err.what()));
  }
}

void AnalyticRequestHandler::handle_update_request(const AnalyticRequest &request) {
  const auto &app_id = *request.app_uuid;
  const auto &stream_uuid = request.stream_uuid;
  const auto &analytic_settings = *request.settings;

  Log::info(LOG_TAG,
            fmt::format("Received UPDATE request for stream:: [app_id: {}, stream_uuid: {}]", app_id, stream_uuid));

  adm_context_.pipeline_manager.update_analytics(stream_uuid, analytic_settings);
}
}