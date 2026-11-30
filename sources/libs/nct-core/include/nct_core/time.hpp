#pragma once

#include <ostream>
#include <chrono>
#include <date/date.h>
#include "serialization.hpp"

namespace nct::datetime {

using Microseconds = std::chrono::microseconds;
using Milliseconds = std::chrono::milliseconds;
using Seconds = std::chrono::seconds;
using Minutes = std::chrono::minutes;
using Hours = std::chrono::hours;

using Timestamp = date::sys_time<std::chrono::milliseconds>;
using HighResolutionTimestamp = date::sys_time<std::chrono::microseconds>;

enum class TimeResolution { HOURS, MINUTES, SECONDS };

[[nodiscard]] Timestamp now();
[[nodiscard]] HighResolutionTimestamp high_resolution_now();
[[nodiscard]] Timestamp from_unix_timestamp_ms(unsigned long long ms);
[[nodiscard]] Timestamp from_unix_timestamp_seconds(unsigned long long seconds);

[[nodiscard]] Timestamp from_iso_string(const std::string& iso_formatted);
[[nodiscard]] std::string to_string(const Timestamp& timestamp, const std::string& zone_name = "");

constexpr std::string_view TIMESTAMP_FORMAT = "%Y-%m-%dT%T%Ez";

class TimestampSerializer : public Serializer<Timestamp> {
 public:
  Timestamp from_json(const nlohmann::json& json) const override;
  nlohmann::json to_json(const Timestamp& object) const override;
};
}