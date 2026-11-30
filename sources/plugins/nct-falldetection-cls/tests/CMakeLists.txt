set(TEST_PACKAGE_NAME nct_fall_detection_tests)
project(${TEST_PACKAGE_NAME})

ADD_EXECUTABLE(
        ${TEST_PACKAGE_NAME}
        zone_filtration_logic_tests.cpp)

NOCTUAI_ADD_GTEST(${TEST_PACKAGE_NAME})

TARGET_INCLUDE_DIRECTORIES(${TEST_PACKAGE_NAME} PRIVATE ../include)
TARGET_LINK_LIBRARIES(${TEST_PACKAGE_NAME} nct_core nct_plugin_common)

add_test(
        NAME ${TEST_PACKAGE_NAME}
        COMMAND ${TEST_PACKAGE_NAME}
)