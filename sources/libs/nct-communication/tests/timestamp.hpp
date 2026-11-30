#pragma once
#include "nct_core/time.hpp"
#include "nct_core/tests/json_helper.hpp"

namespace nct {

constexpr unsigned long long timestamp_ms = 1655480128238ULL;

test::JsonHelper create_json_timestamp_resolver();

#ifdef PLATFORM_TEGRA
constexpr std::string_view SAMPLE_TIMESTAMP_SERIALIZED = "2022-06-17T17:35:28.238+02:00";
#else
constexpr std::string_view SAMPLE_TIMESTAMP_SERIALIZED = "2022-06-17T15:35:28.238+00:00";
#endif
const datetime::Timestamp SAMPLE_TIMESTAMP = datetime::from_unix_timestamp_ms(timestamp_ms);

}