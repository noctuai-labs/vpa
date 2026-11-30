set(PACKAGE_NAME nct_firesmoke_model_runner_benchmarks)
set(CAM_BENCHMARK_NAME nct_firesmoke_cam_model_runner_benchmarks)

project(${PACKAGE_NAME})

ADD_EXECUTABLE(
        ${PACKAGE_NAME}
        benchmark.cpp
)

ADD_EXECUTABLE(
        ${CAM_BENCHMARK_NAME}
        benchmark_cam.cpp
)

target_include_directories(${PACKAGE_NAME} PRIVATE ../include)
target_include_directories(${CAM_BENCHMARK_NAME} PRIVATE ../include)
TARGET_LINK_LIBRARIES(${PACKAGE_NAME} nct_firesmoke_classifiers nct_opencv)
TARGET_LINK_LIBRARIES(${CAM_BENCHMARK_NAME} nct_firesmoke_classifiers nct_opencv)

NOCTUAI_ADD_BENCHMARK(${PACKAGE_NAME})
NOCTUAI_ADD_BENCHMARK(${CAM_BENCHMARK_NAME})
