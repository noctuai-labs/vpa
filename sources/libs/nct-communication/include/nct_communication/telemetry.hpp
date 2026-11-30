#pragma once

#include "message.hpp"
#include "nct_core/ml/telemetry.hpp"

namespace nct::communication {
using TelemetryMessage = Message<ml::Telemetry>;
using TelemetryMessageSerializer = MessageSerializer<ml::Telemetry, ml::TelemetrySerializer>;
}