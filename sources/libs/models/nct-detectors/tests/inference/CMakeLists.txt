set(TEST_PACKAGE_NAME detector_inference_tests)

project(${TEST_PACKAGE_NAME})

ADD_EXECUTABLE(
        ${TEST_PACKAGE_NAME}
        yolox_s_model_runner_test.cpp
        model_instance_check.cpp
        postprocessing_3_separate_tensors.cpp
        main.cpp)

NOCTUAI_ADD_GTEST(${TEST_PACKAGE_NAME})

NCT_DEFINE_ASSET_TEST_DIR(${TEST_PACKAGE_NAME} assets)
TARGET_INCLUDE_DIRECTORIES(${TEST_PACKAGE_NAME} PRIVATE ../../include)
TARGET_LINK_LIBRARIES(${TEST_PACKAGE_NAME} nct_detectors nct_core)

add_test(NAME ${TEST_PACKAGE_NAME}
        COMMAND ${TEST_PACKAGE_NAME})