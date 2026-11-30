#include <gtest/gtest.h>

#include <nct_administration/stream_monitor.hpp>

namespace nct::adm {
using namespace datetime;
using settings::StreamTimeouts;

using std::this_thread::sleep_for;

Timestamp operator+(const Timestamp &rhs, int seconds) { return rhs + Seconds(seconds); }

using HistoryVector = std::vector<std::pair<UUID, StreamState>>;
struct MockedCallback {
  HistoryVector &history;

  void operator()(const communication::StreamStatus &stream_status) {
    history.push_back({stream_status.stream_uuid, stream_status.status});
  }
};

class StreamMonitorTaskTest : public testing::Test {
 protected:
  StreamTimeouts timeouts = StreamTimeouts(Seconds(10), Seconds(5));
  Timestamp BASE_TS = datetime::now();
  Timestamp VALID_CONNECTED_TS = BASE_TS + 2;
  Timestamp NOT_FOUND_TS = BASE_TS + 11;
  Timestamp DISCONNECTED_TS = VALID_CONNECTED_TS + 6;
  Timestamp RECONNECTED_TS = DISCONNECTED_TS + 1;
  Milliseconds ASYNC_TIMEOUT = Milliseconds(50);

  UUID TEST_UUID_1 = "f768e21e-5ebf-11ed-9b6a-0242ac120002";
  UUID TEST_UUID_2 = "f768e50c-5ebf-11ed-9b6a-0242ac120002";
};

TEST_F(StreamMonitorTaskTest, CheckRegisteringStream) {
  //  given:
  StreamMonitorTask monitor = StreamMonitorTask(timeouts);

  // then:
  monitor.register_stream(TEST_UUID_1, BASE_TS);
  monitor.register_stream(TEST_UUID_2, BASE_TS);
}

TEST_F(StreamMonitorTaskTest, CheckRegisteringTheSameStreamTice) {
  StreamMonitorTask monitor = StreamMonitorTask(timeouts);

  // then:
  monitor.register_stream(TEST_UUID_1, BASE_TS);
  EXPECT_THROW(monitor.register_stream(TEST_UUID_1, BASE_TS), StreamAlreadyRegistered);
}

TEST_F(StreamMonitorTaskTest, CheckUnregisteringStream) {
  StreamMonitorTask monitor = StreamMonitorTask(timeouts);

  // then:
  monitor.register_stream(TEST_UUID_1, BASE_TS);
  monitor.unregister_stream(TEST_UUID_1, BASE_TS);
}

TEST_F(StreamMonitorTaskTest, CheckUnregisteringUnknownStream) {
  StreamMonitorTask monitor = StreamMonitorTask(timeouts);

  // then:
  monitor.register_stream(TEST_UUID_1, BASE_TS);
  EXPECT_THROW(monitor.unregister_stream(TEST_UUID_2, BASE_TS), UnknownStreamError);
}

TEST_F(StreamMonitorTaskTest, CheckConnectedCallbackCalled) {
  //  given:
  StreamMonitorTask monitor = StreamMonitorTask(timeouts);
  monitor.register_stream(TEST_UUID_1, BASE_TS);
  monitor.ping_alive(TEST_UUID_1);

  HistoryVector history;
  auto connection = communication::AppBroker::get_instance().on_stream_status(MockedCallback{history});

  //  when:
  monitor.tick(VALID_CONNECTED_TS);
  sleep_for(Milliseconds(ASYNC_TIMEOUT));

  //  then:
  EXPECT_EQ(history, HistoryVector({std::make_pair(TEST_UUID_1, StreamState::CONNECTED)}));
}

TEST_F(StreamMonitorTaskTest, CheckConnectedCallbackCalledOnlyOnce) {
  //  given:
  StreamMonitorTask monitor = StreamMonitorTask(timeouts);
  monitor.register_stream(TEST_UUID_1, BASE_TS);
  monitor.ping_alive(TEST_UUID_1);

  HistoryVector history;
  auto connection = communication::AppBroker::get_instance().on_stream_status(MockedCallback{history});

  //  when:
  monitor.tick(VALID_CONNECTED_TS);
  monitor.tick(VALID_CONNECTED_TS + 1);
  sleep_for(Milliseconds(ASYNC_TIMEOUT));

  //  then:
  EXPECT_EQ(history, HistoryVector({std::make_pair(TEST_UUID_1, StreamState::CONNECTED)}));
}

TEST_F(StreamMonitorTaskTest, CheckNotFoundCallbackCalledOnce) {
  //  given:
  StreamMonitorTask monitor = StreamMonitorTask(timeouts);
  monitor.register_stream(TEST_UUID_1, BASE_TS);

  HistoryVector history;
  auto connection = communication::AppBroker::get_instance().on_stream_status(MockedCallback{history});

  //  when:
  monitor.tick(NOT_FOUND_TS);
  monitor.tick(NOT_FOUND_TS + 1);
  sleep_for(Milliseconds(ASYNC_TIMEOUT));

  //  then:
  EXPECT_EQ(history, HistoryVector({std::make_pair(TEST_UUID_1, StreamState::NOT_FOUND)}));
}

TEST_F(StreamMonitorTaskTest, CheckDisconnectedCallbackCalled) {
  //  given:
  StreamMonitorTask monitor = StreamMonitorTask(timeouts);
  monitor.register_stream(TEST_UUID_1, BASE_TS);
  monitor.ping_alive(TEST_UUID_1, BASE_TS);

  HistoryVector history;
  auto connection = communication::AppBroker::get_instance().on_stream_status(MockedCallback{history});

  //  then:
  monitor.tick(VALID_CONNECTED_TS);
  monitor.tick(DISCONNECTED_TS);
  monitor.tick(DISCONNECTED_TS + 1);
  sleep_for(Milliseconds(ASYNC_TIMEOUT));

  //  then:
  EXPECT_EQ(history, HistoryVector({std::make_pair(TEST_UUID_1, StreamState::CONNECTED),
                                    std::make_pair(TEST_UUID_1, StreamState::CONNECTION_LOST)}));
}

TEST_F(StreamMonitorTaskTest, CheckReconnectedCallbackCalled) {
  //  given:
  StreamMonitorTask monitor = StreamMonitorTask(timeouts);
  monitor.register_stream(TEST_UUID_1, BASE_TS);
  monitor.ping_alive(TEST_UUID_1, BASE_TS);

  HistoryVector history;
  auto connection = communication::AppBroker::get_instance().on_stream_status(MockedCallback{history});

  //  then:
  monitor.tick(VALID_CONNECTED_TS);
  monitor.tick(DISCONNECTED_TS);
  monitor.ping_alive(TEST_UUID_1, RECONNECTED_TS);
  monitor.tick(RECONNECTED_TS);
  monitor.tick(RECONNECTED_TS + 1);
  sleep_for(Milliseconds(ASYNC_TIMEOUT));

  EXPECT_EQ(history, HistoryVector({std::make_pair(TEST_UUID_1, StreamState::CONNECTED),
                                    std::make_pair(TEST_UUID_1, StreamState::CONNECTION_LOST),
                                    std::make_pair(TEST_UUID_1, StreamState::CONNECTED)}));
}

TEST_F(StreamMonitorTaskTest, CheckDoubleStreams) {
  //  given:
  StreamMonitorTask monitor = StreamMonitorTask(timeouts);
  monitor.register_stream(TEST_UUID_1, BASE_TS);
  monitor.register_stream(TEST_UUID_2, BASE_TS);

  HistoryVector history;
  auto connection = communication::AppBroker::get_instance().on_stream_status(MockedCallback{history});

  //  then:
  monitor.ping_alive(TEST_UUID_1, VALID_CONNECTED_TS);
  monitor.tick(VALID_CONNECTED_TS);
  monitor.ping_alive(TEST_UUID_1, NOT_FOUND_TS);
  monitor.tick(NOT_FOUND_TS);
  monitor.tick(NOT_FOUND_TS + 1);
  sleep_for(Milliseconds(ASYNC_TIMEOUT));

  EXPECT_EQ(history, HistoryVector({std::make_pair(TEST_UUID_1, StreamState::CONNECTED),
                                    std::make_pair(TEST_UUID_2, StreamState::NOT_FOUND)}));
}

TEST_F(StreamMonitorTaskTest, CheckUnregisteringWorks) {
  //  given:
  StreamMonitorTask monitor = StreamMonitorTask(timeouts);
  monitor.register_stream(TEST_UUID_1, BASE_TS);
  monitor.register_stream(TEST_UUID_2, BASE_TS);

  HistoryVector history;
  auto connection = communication::AppBroker::get_instance().on_stream_status(MockedCallback{history});

  //  then:
  monitor.ping_alive(TEST_UUID_1, VALID_CONNECTED_TS);

  monitor.tick(VALID_CONNECTED_TS);
  monitor.ping_alive(TEST_UUID_1, NOT_FOUND_TS);
  monitor.unregister_stream(TEST_UUID_2);
  monitor.tick(NOT_FOUND_TS);
  monitor.tick(NOT_FOUND_TS + 1);

  sleep_for(Milliseconds(ASYNC_TIMEOUT));

  EXPECT_EQ(history, HistoryVector({std::make_pair(TEST_UUID_1, StreamState::CONNECTED)}));
}

TEST_F(StreamMonitorTaskTest, CheckConnectedCallbackOnMultipleStreams) {
  //  given:
  StreamMonitorTask monitor = StreamMonitorTask(timeouts);

  HistoryVector history;
  auto connection = communication::AppBroker::get_instance().on_stream_status(MockedCallback{history});

  monitor.register_stream(TEST_UUID_1, BASE_TS);
  monitor.register_stream(TEST_UUID_2, BASE_TS);

  //  then:
  monitor.ping_alive(TEST_UUID_1, VALID_CONNECTED_TS);
  monitor.ping_alive(TEST_UUID_2, VALID_CONNECTED_TS);

  monitor.tick(VALID_CONNECTED_TS);
  monitor.tick(VALID_CONNECTED_TS + 1);
  sleep_for(Milliseconds(ASYNC_TIMEOUT));

  EXPECT_EQ(std::set(history.begin(), history.end()), std::set({std::make_pair(TEST_UUID_1, StreamState::CONNECTED),
                                                                std::make_pair(TEST_UUID_2, StreamState::CONNECTED)}));
}

TEST_F(StreamMonitorTaskTest, CheckNoActionOnMultipleStreams) {
  //  given:
  StreamMonitorTask monitor = StreamMonitorTask(timeouts);

  HistoryVector history;
  auto connection = communication::AppBroker::get_instance().on_stream_status(MockedCallback{history});

  monitor.register_stream(TEST_UUID_1, BASE_TS);
  monitor.register_stream(TEST_UUID_2, BASE_TS);

  //  then:
  monitor.tick(VALID_CONNECTED_TS);
  monitor.tick(VALID_CONNECTED_TS + 1);
  sleep_for(Milliseconds(ASYNC_TIMEOUT));

  EXPECT_EQ(history, HistoryVector());
}

TEST_F(StreamMonitorTaskTest, CheckNotFoundOnMultipleStreams) {
  //  given:
  StreamMonitorTask monitor = StreamMonitorTask(timeouts);

  HistoryVector history;
  auto connection = communication::AppBroker::get_instance().on_stream_status(MockedCallback{history});

  monitor.register_stream(TEST_UUID_1, BASE_TS);
  monitor.register_stream(TEST_UUID_2, BASE_TS);

  //  then:
  monitor.tick(NOT_FOUND_TS);
  monitor.tick(NOT_FOUND_TS + 1);
  sleep_for(Milliseconds(ASYNC_TIMEOUT));

  EXPECT_EQ(std::set(history.begin(), history.end()), std::set({std::make_pair(TEST_UUID_1, StreamState::NOT_FOUND),
                                                                std::make_pair(TEST_UUID_2, StreamState::NOT_FOUND)}));
}

TEST_F(StreamMonitorTaskTest, CheckNotFoundNotTriggeredMultipleTimes) {
  //  given:
  StreamMonitorTask monitor = StreamMonitorTask(timeouts);

  HistoryVector history;
  auto connection = communication::AppBroker::get_instance().on_stream_status(MockedCallback{history});

  monitor.register_stream(TEST_UUID_1, BASE_TS);

  //  then:
  monitor.tick(NOT_FOUND_TS);
  monitor.tick(NOT_FOUND_TS + 150);
  sleep_for(Milliseconds(ASYNC_TIMEOUT));

  EXPECT_EQ(history, HistoryVector({std::make_pair(TEST_UUID_1, StreamState::NOT_FOUND)}));
}
}
