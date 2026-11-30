#include "video_processing/communication/poison_pill_handler.hpp"
#include "logging.hpp"
#include <nct_administration/pipeline_manager.hpp>

namespace nct::communication {

void PoisonPillHandler::operator()(const PoisonPill &poison_pill) const {
  Log::info(LOG_TAG, "Received poison pill message");

  const auto &to_kill_app_uuid = poison_pill.app_uuid;
  if (to_kill_app_uuid == adm_context_.app_id_provider.get()) {
    Log::info(LOG_TAG, "Received request to stop given VPA instance. Dobra, nara...");

    quick_exit(100);
  } else {
    Log::info(LOG_TAG,
              fmt::format("Ignoring the poison pill message - it's not suited for this instance: [{}, to kill: {}]",
                          adm_context_.app_id_provider.get(), to_kill_app_uuid));
  }
}

}