set(TEST_PACKAGE_NAME nct_core_tests)

project(${TEST_PACKAGE_NAME})

ADD_EXECUTABLE(
        ${TEST_PACKAGE_NAME}
        main.cpp
        sequence_buffer_processing_policy_test.cpp
        time_tests.cpp
        batched_results/batched_results_tests.cpp
        geometry/inference_area_calculator_tests.cpp
        geometry/parse_resolution.cpp
        geometry/point_tests.cpp
        geometry/polygon_tests.cpp
        geometry/rect_tests.cpp
        ml/chunked_batch_runner_test.cpp
        ml/score_interpreter_tests.cpp
        smoothing/exponential_smoothing_tests.cpp
        utils/mat_utils_tests.cpp
        utils/periodic_task_tests.cpp
        frame/float_to_hwc.cpp
        frame/float_to_chw.cpp
        frame/transformers/straightforward_transformert_test.cpp
        frame/transformers/maintain_aspect_ratio_transformer_tests.cpp
        frame/transformers/maintain_aspect_ratio_bottom_right_pad_transformer_tests.cpp
        frame/transformers/mosaic_content_placer_tests.cpp
        frame/transformers/mosaic_frame_grid_test.cpp
        frame/transformers/dummy_batched_frames.hpp
        ml/tasks/pose_estimation/skeleton_test.cpp
        ml/tasks/action_recognition/action_scores_test.cpp
        ml/tasks/action_recognition/skeleton_sequence_tests.cpp
        utils/env_tests.cpp
        performance/report_test.cpp
        utils/object_pool_test.cpp
        meta/batch_meta_tests.cpp tests/json_helper_test.cpp
        utils/filesystem_test.cpp
        base64_test.cpp
        smoothing/max_change_rate_smoothing_test.cpp
        filesystem/path_merge.cpp
        filesystem/path_from_datetime.cpp
        geometry/serialization_tests.cpp
        stream_validation.cpp
        ml/tasks/bed_exit/settings_test.cpp
        ml/tasks/bed_exit/telemetry_test.cpp
        ml/tasks/detector/telemetry_test.cpp
        ml/tasks/detector/settings_test.cpp
        ml/tasks/fall_detection/settings_test.cpp
        ml/tasks/fall_detection/telemetry_test.cpp
        ml/tasks/fire_smoke/settings_test.cpp
        ml/tasks/fire_smoke/telemetry_test.cpp
        ml/tasks/flare_inspection/settings_test.cpp
        ml/tasks/flare_inspection/telemetry_test.cpp
        ml/tasks/intruder_detection/settings_test.cpp
        ml/tasks/intruder_detection/telemetry_test.cpp
        ml/tasks/ppe/settings_test.cpp
        ml/tasks/ppe/telemetry_test.cpp
)

NCT_DEFINE_ASSET_TEST_DIR(${TEST_PACKAGE_NAME} assets)
target_include_directories(${TEST_PACKAGE_NAME} PRIVATE ../include)
NOCTUAI_ADD_GTEST(${TEST_PACKAGE_NAME})

TARGET_LINK_LIBRARIES(${TEST_PACKAGE_NAME} nct_core nct_settings)
NOCTUAI_ADD_BOOST(${PROJECT_NAME} boost_filesystem)

add_test(NAME ${TEST_PACKAGE_NAME}
        COMMAND ${TEST_PACKAGE_NAME})
