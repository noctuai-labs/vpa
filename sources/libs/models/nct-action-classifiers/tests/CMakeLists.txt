set(TEST_PACKAGE_NAME nct_action_classifiers_model_tests)

project(${TEST_PACKAGE_NAME})

ADD_EXECUTABLE(
        ${TEST_PACKAGE_NAME}
        main.cpp
        st_gcn_model_instance_tests.cpp
        preprocessing/sequence_normalizer_tests.cpp
        st_gcn_model_runner_tests.cpp
        sequence_helpers.hpp
        sequence_helpers.cpp
        postprocessing/confidence_extractor_tests.cpp
)

NOCTUAI_ADD_GTEST(${TEST_PACKAGE_NAME})
NCT_DEFINE_ASSET_TEST_DIR(${TEST_PACKAGE_NAME} assets)
TARGET_INCLUDE_DIRECTORIES(${TEST_PACKAGE_NAME} PRIVATE ../include)
TARGET_LINK_LIBRARIES(${TEST_PACKAGE_NAME} nct_action_classifiers nct_settings nct_opencv)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ../../nct-opencv/include)

add_test(NAME ${TEST_PACKAGE_NAME}
        COMMAND ${TEST_PACKAGE_NAME})