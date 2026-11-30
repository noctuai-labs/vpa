set(TEST_PACKAGE_NAME nct_communication_tests)

PROJECT(${TEST_PACKAGE_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

ADD_EXECUTABLE(
        ${TEST_PACKAGE_NAME}
        main.cpp
        timestamp.hpp
        timestamp.cpp
        serialization/envelope_serialization.cpp
        serialization/hartbeat_payload_serialization.cpp
        serialization/startup_payload_serialization.cpp
        serialization/frame_saved_payload_serialization.cpp
        serialization/stream_status_payload_serialization.cpp
        serialization/poison_pill_payload_serializer.cpp
        serialization/analytic_control_response_serialization.cpp
        serialization/analytic_control_serialization.cpp
)


NOCTUAI_ADD_GTEST(${TEST_PACKAGE_NAME})
NCT_DEFINE_ASSET_TEST_DIR(${TEST_PACKAGE_NAME} assets)

SET_TARGET_PROPERTIES(${TEST_PACKAGE_NAME} PROPERTIES LINKER_LANGUAGE CXX)
TARGET_LINK_LIBRARIES(${TEST_PACKAGE_NAME} nct_communication nct_core nct_kafka)

add_test(NAME ${TEST_PACKAGE_NAME}
        COMMAND ${TEST_PACKAGE_NAME})