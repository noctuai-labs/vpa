set(TEST_PACKAGE_NAME motion_anomaly_tests)

project(${TEST_PACKAGE_NAME})

ADD_EXECUTABLE(
        ${TEST_PACKAGE_NAME}
        motion_anomaly_tests.cpp
        main.cpp)

NOCTUAI_ADD_GTEST(${TEST_PACKAGE_NAME})
NCT_DEFINE_ASSET_TEST_DIR(${TEST_PACKAGE_NAME} assets)

TARGET_LINK_LIBRARIES(${TEST_PACKAGE_NAME} nct_core nct_opencv nct_motion_anomaly_classifier)

add_test(
        NAME ${TEST_PACKAGE_NAME}
        COMMAND ${TEST_PACKAGE_NAME}
)