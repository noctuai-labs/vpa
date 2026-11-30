set(TEST_PACKAGE_NAME pose-estimator-tests)

project(${TEST_PACKAGE_NAME})

ADD_EXECUTABLE(
        ${TEST_PACKAGE_NAME}
        peak_finder_test.cpp
        peak_refiner_tests.cpp
        topology_builder_tests.cpp
        score_graph_builder_tests.cpp
        assignment_maker_tests.cpp
        parts_connector_tests.cpp
        skeletons_extractor_tests.cpp
        tensor_shape_validator_tests.cpp
        skeletons_filter_test.cpp
        postprocessor_tests.cpp model_runner_test.cpp)

NOCTUAI_ADD_GTEST(${TEST_PACKAGE_NAME})
NCT_DEFINE_ASSET_TEST_DIR(${TEST_PACKAGE_NAME} assets)

TARGET_LINK_LIBRARIES(${TEST_PACKAGE_NAME} nct_pose_estimators nct_core nct_opencv nct_settings)

add_test(
        NAME ${TEST_PACKAGE_NAME}
        COMMAND ${TEST_PACKAGE_NAME}
)