#include "nct_administration/app_id.hpp"
#include "logging.hpp"

namespace nct::adm {

AppIDProvider::AppIDProvider() {
  uuid_ = generate_uuid();
  Log::debug(LOG_TAG, fmt::format("Created AppID provider with ID: {}", uuid_));
}

const UUID &AppIDProvider::get() const {
  return uuid_;
}

void AppIDProvider::override(const UUID &uuid) {
  uuid_ = uuid;
  Log::debug(LOG_TAG, fmt::format("Generated AppID was overriden to: {}", uuid_));
}

}