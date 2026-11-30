#include "nct_core/time.hpp"

#include <date/tz.h>
#include <sstream>

namespace nct::datetime {

using namespace std::chrono;
using namespace date;

Timestamp now() { return make_zoned(current_zone(), floor<milliseconds>(system_clock::now())).get_sys_time(); }

HighResolutionTimestamp high_resolution_now() {
  return make_zoned(current_zone(), floor<microseconds>(system_clock::now())).get_sys_time();
}

Timestamp from_unix_timestamp_ms(unsigned long long int ms) { return Timestamp(std::chrono::milliseconds(ms)); }

[[nodiscard]] Timestamp from_unix_timestamp_seconds(unsigned long long seconds) {
  return Timestamp(std::chrono::milliseconds(seconds * 1000));
}

Timestamp from_iso_string(const std::string &iso_formatted) {
  Timestamp timestamp;
  std::istringstream stream{iso_formatted};
  stream >> parse(TIMESTAMP_FORMAT.data(), timestamp);

  return timestamp;
}

std::string to_string(const Timestamp &timestamp, const std::string &zone_name) {
  auto zone = (!zone_name.empty()) ? locate_zone(zone_name) : current_zone();
  auto zoned = make_zoned(zone, timestamp);
  return format(TIMESTAMP_FORMAT.data(), zoned);
}

Timestamp TimestampSerializer::from_json(const nlohmann::json &json) const {
  return from_iso_string(json.get<std::string>());
}

nlohmann::json TimestampSerializer::to_json(const Timestamp &object) const { return to_string(object); }
}