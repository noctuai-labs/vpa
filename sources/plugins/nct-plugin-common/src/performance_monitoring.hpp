#pragma once
#include <nct_core/plugin/workload.hpp>
#include "nct_communication/broker.hpp"

namespace nct {

void report_performance_metrics_if_available(const ml::AWorkload &workload);

}