set(TEST_PACKAGE_NAME nct_kafka_tests)

PROJECT(${TEST_PACKAGE_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

if (INTEGRATION_TESTS_KAFKA)

    ADD_EXECUTABLE(
            ${TEST_PACKAGE_NAME}
            kafka_handler_tests.cpp
            main.cpp
    )

    NOCTUAI_ADD_GTEST(${TEST_PACKAGE_NAME})
    SET_TARGET_PROPERTIES(${TEST_PACKAGE_NAME} PROPERTIES LINKER_LANGUAGE CXX)
    TARGET_LINK_LIBRARIES(${TEST_PACKAGE_NAME} nct_kafka nct_core)

    add_test(NAME ${TEST_PACKAGE_NAME} COMMAND ${TEST_PACKAGE_NAME})

endif ()

PROJECT(nct_kafka_settings_test VERSION ${PROJECT_VERSION} LANGUAGES CXX)

ADD_EXECUTABLE(
        nct_kafka_settings_test
        kafka_settings_json_test.cpp
        main.cpp
)
NOCTUAI_ADD_GTEST(nct_kafka_settings_test)
NCT_DEFINE_ASSET_TEST_DIR(nct_kafka_settings_test assets)
SET_TARGET_PROPERTIES(nct_kafka_settings_test PROPERTIES LINKER_LANGUAGE CXX)
TARGET_LINK_LIBRARIES(nct_kafka_settings_test nct_kafka nct_core)
add_test(NAME nct_kafka_settings_test COMMAND nct_kafka_settings_test)
