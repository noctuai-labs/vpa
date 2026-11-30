set(TEST_PACKAGE_NAME detector_postprocessing_tests)

project(${TEST_PACKAGE_NAME})

ADD_EXECUTABLE(
        ${TEST_PACKAGE_NAME}
        nms_tests.cpp
        candidate_parser_3_tensors.cpp
        #        batched_postprocessor_3_tensors.cpp
        #        candidate_parser_nms_enchancments.cpp
        #        candidate_parser_confidence_enhancement_test.cpp
        main.cpp)

NOCTUAI_ADD_GTEST(${TEST_PACKAGE_NAME})

TARGET_INCLUDE_DIRECTORIES(${TEST_PACKAGE_NAME} PRIVATE ../../include)
TARGET_LINK_LIBRARIES(${TEST_PACKAGE_NAME} nct_detectors nct_core)

add_test(NAME ${TEST_PACKAGE_NAME}
        COMMAND ${TEST_PACKAGE_NAME})