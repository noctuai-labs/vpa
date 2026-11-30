#include "timestamp.hpp"

namespace nct {

test::JsonHelper create_json_timestamp_resolver() {
  return test::JsonHelper(
      test::ReplacementsMap({
                                {"TIMESTAMP", std::string(SAMPLE_TIMESTAMP_SERIALIZED)}
                            })
  );
}

}