set(TEST_PACKAGE_NAME nct_detector_benchmarks)

project(${TEST_PACKAGE_NAME})

ADD_EXECUTABLE(
        ${TEST_PACKAGE_NAME}
        yolo_v5s.cpp
        yolox_fall_detection.cpp
        nms.cpp
)

target_include_directories(${TEST_PACKAGE_NAME} PRIVATE ../include)

NCT_DEFINE_ASSET_TEST_DIR(${TEST_PACKAGE_NAME} assets)
TARGET_LINK_LIBRARIES(${TEST_PACKAGE_NAME} nct_detectors nct_opencv)
NOCTUAI_ADD_BENCHMARK(${TEST_PACKAGE_NAME})
