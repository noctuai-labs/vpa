set(TEST_PACKAGE_NAME detector_sahi_tests)

project(${TEST_PACKAGE_NAME})

ADD_EXECUTABLE(
        ${TEST_PACKAGE_NAME}
        sahi_tests.cpp
        main.cpp)

NOCTUAI_ADD_GTEST(${TEST_PACKAGE_NAME})

TARGET_INCLUDE_DIRECTORIES(${TEST_PACKAGE_NAME} PRIVATE ../../include/nct_detectors/sahi)
TARGET_LINK_LIBRARIES(${TEST_PACKAGE_NAME} nct_detectors nct_core)

add_test(NAME ${TEST_PACKAGE_NAME}
        COMMAND ${TEST_PACKAGE_NAME})