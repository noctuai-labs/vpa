#include <gtest/gtest.h>
#include "nct_communication/poison_pill.hpp"
#include "nct_communication/serializers/stream_status_json.hpp"

#include "../json_utils.hpp"
#include "../timestamp.hpp"

#include "../messages.hpp"

namespace nct::communication {

struct TestStatusParam {
  std::string status_name;
  StreamState state;
};

class JSONStreamStatisMessageSerializerTests : public ::testing::TestWithParam<TestStatusParam> {
 protected:
  const UUID stream_id = "aecdd78a-2873-11ed-a261-0242ac120002";
  const UUID app_id = "f939d0c8-4941-11ed-b878-0242ac120002";
};

TEST_P(JSONStreamStatisMessageSerializerTests, CheckCanSerialize) {
  //  given:
  auto params = GetParam();
  auto message = StreamStatusMessage(StreamStatus(stream_id, app_id, params.state), SAMPLE_TIMESTAMP);

  auto expected = create_sample_stream_status_message(stream_id, app_id, std::string(SAMPLE_TIMESTAMP_SERIALIZED),
                                                      params.status_name);
  auto serializer = create_stream_status_serializer();

  //  when:
  auto serialized = serializer->serialize(message);
  auto deserialized = serializer->deserialize(expected);

  //  then:
  testing::check_json_content_equal(serialized, expected);
  EXPECT_EQ(deserialized, message);
}

INSTANTIATE_TEST_SUITE_P(JSONStreamStatisMessageSerializerTests, JSONStreamStatisMessageSerializerTests,
                         ::testing::Values(TestStatusParam{"QUEUED", StreamState::QUEUED},
                                           TestStatusParam{"CONNECTING", StreamState::CONNECTING},
                                           TestStatusParam{"CONNECTED", StreamState::CONNECTED},
                                           TestStatusParam{"CONNECTION_LOST", StreamState::CONNECTION_LOST},
                                           TestStatusParam{"NOT_FOUND", StreamState::NOT_FOUND},
                                           TestStatusParam{"INVALID_CREDENTIALS", StreamState::INVALID_CREDENTIALS},
                                           TestStatusParam{"REMOVED", StreamState::REMOVED},
                                           TestStatusParam{"INVALID_CONFIGURATION", StreamState::INVALID_CONFIGURATION},
                                           TestStatusParam{"REFUSED_ALREADY_REGISTERED",
                                                           StreamState::REFUSED_ALREADY_REGISTERED}));
}