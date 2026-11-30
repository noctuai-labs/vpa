set(TEST_PACKAGE_NAME nct_falldetection_model_tests)

project(${TEST_PACKAGE_NAME})

ADD_EXECUTABLE(
        ${TEST_PACKAGE_NAME}
        model_instance_test.cpp
        model_runner_test.cpp
        main.cpp)

NOCTUAI_ADD_GTEST(${TEST_PACKAGE_NAME})
NCT_DEFINE_ASSET_TEST_DIR(${TEST_PACKAGE_NAME} assets)
TARGET_INCLUDE_DIRECTORIES(${TEST_PACKAGE_NAME} PRIVATE ../include)
TARGET_LINK_LIBRARIES(${TEST_PACKAGE_NAME} nct_fall_classifiers nct_settings nct_opencv)

add_test(NAME ${TEST_PACKAGE_NAME}
        COMMAND ${TEST_PACKAGE_NAME})