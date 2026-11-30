#include "nct_administration/context.hpp"
#include "nct_administration/stream_id_mapper.hpp"

#include "logging.hpp"

#include <nct_core/utils/uuid.hpp>
#include <nct_core/utils/env.hpp>

namespace nct::adm {

constexpr std::string_view SUPERVISOR_INTERVAL_MS_ENV = "VPA_STREAM_SUPERVISOR_INTERVAL_MS";
constexpr std::string_view CONNECTION_LOST_TIMEOUT_MS_NAME = "CONNECTION_LOST_TIMEOUT_MS";
constexpr std::string_view NOT_FOUND_TIMEOUT_MS_NAME = "NOT_FOUND_TIMEOUT_MS";
constexpr int SUPERVISOR_DEFAULT_INTERVAL_MS = 2500;
constexpr int NOT_FOUND_DEFAULT_TIMEOUT_MS = 15000;
constexpr int CONNECTION_LOST_DEFAULT_TIMEOUT_MS = 10000;

datetime::Milliseconds read_supervisor_interval() {
  static auto task_interval_ms = EnvProvider::get(SUPERVISOR_INTERVAL_MS_ENV, SUPERVISOR_DEFAULT_INTERVAL_MS);
  return datetime::Milliseconds(task_interval_ms);
}

settings::StreamTimeouts read_timeouts() {
  return settings::StreamTimeouts(
      datetime::Milliseconds(EnvProvider::get(NOT_FOUND_TIMEOUT_MS_NAME, NOT_FOUND_DEFAULT_TIMEOUT_MS)),
      datetime::Milliseconds(EnvProvider::get(CONNECTION_LOST_TIMEOUT_MS_NAME, CONNECTION_LOST_DEFAULT_TIMEOUT_MS)));
}

Context::Context()
    : app_id_provider(), stream_id_resolver(), stream_supervisor(read_timeouts(), read_supervisor_interval()) {}

Context &Context::get_instance() {
  static auto instance = Context();

  return instance;
}

void Context::initialize(std::shared_ptr<IPipeline> pipeline) {
  pipeline_manager.initialize(pipeline);
  one_application_pipeline_manager.initialize(pipeline);
}

}
