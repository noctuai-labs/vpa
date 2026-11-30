#include "nct_core/performance/report.hpp"
#include <fmt/format.h>
#include <iomanip>

namespace nct::perf {

Report::Report(int batch_size, const MeasurementTag &name, Timings &&timings) :
    batch_size(batch_size), name(std::string(name)), timings(std::move(timings)) {
}

bool Report::operator==(const Report &rhs) const {
  return batch_size == rhs.batch_size &&
      name == rhs.name &&
      timings == rhs.timings;
}

bool Report::operator!=(const Report &rhs) const {
  return !(rhs == *this);
}

Report &Report::operator+=(const Timings &rhs) {
  for (auto &[key, timing] : rhs) {
    this->timings[key] = timing;
  }

  return *this;
}

Report &Report::operator+=(const Report &rhs) {
  for (auto &[key, timing] : rhs.timings) {
    this->timings[fmt::format("{}/{}", rhs.name.data(), key)] = timing;
  }

  return *this;
}

Report &Report::operator+=(const std::optional<Report> &rhs) {
  if (rhs) {
    this->operator+=(*rhs);
  }

  return *this;
}

std::ostream &operator<<(std::ostream &os, const Report &report) {
  os << " name: " << report.name << " batch_size: " << report.batch_size << " timings:";

  for (const auto& [key, val] : report.timings) {
    os << '\n' <<  std::setw(40) << key << ":\t" << std::setw(5) << datetime::Microseconds(val).count() / 1000.f << "ms";
  }

  return os;
}

ReportProbe::ReportProbe(Timings &timings, const datetime::HighResolutionTimestamp &timestamp) :
    timings_(timings), start_timestamp_(timestamp), reference_timestamp_(timestamp) {
}

void ReportProbe::report(const MeasurementTag &tag, const datetime::HighResolutionTimestamp now) {
#ifdef MEASURE_PERFORMANCE
  timings_[std::string(tag)] = now - reference_timestamp_;
  reference_timestamp_ = now;
#endif
}

void ReportProbe::report_total(const MeasurementTag &tag, const datetime::HighResolutionTimestamp now) {
#ifdef MEASURE_PERFORMANCE
  timings_[std::string(tag)] = now - start_timestamp_;;
#endif
}

std::optional<Report> PerformanceObservable::get_last_performance_report() const {
  return std::nullopt;
}

}