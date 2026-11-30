#include "nct_administration/exceptions.hpp"
#include <fmt/format.h>

namespace nct::adm {

AnalyticAlreadyEnabled::AnalyticAlreadyEnabled(const UUID &stream_uuid) :
    NoctuaiError(fmt::format("Analytic ... for stream: {} was already enabled", stream_uuid)) {}

UnknownStreamError::UnknownStreamError(const UUID &stream_uuid) :
    NoctuaiError(fmt::format("Stream [uuid: {}] is not known.", stream_uuid)) {}

AnalyticWasNotEnabled::AnalyticWasNotEnabled(const UUID &stream_uuid, const Analytics &analytics) :
    NoctuaiError(fmt::format("Analytic ... for stream: {} was not enabled", stream_uuid)) {}

}