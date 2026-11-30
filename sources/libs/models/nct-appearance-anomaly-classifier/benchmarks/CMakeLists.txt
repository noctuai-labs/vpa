set(PACKAGE_NAME nct_appearance_anomaly_classifiers_model_runner_benchmarks)
project(${PACKAGE_NAME})

ADD_EXECUTABLE(
        ${PACKAGE_NAME}
        benchmark.cpp
)
target_include_directories(${PACKAGE_NAME} PRIVATE ../include)
TARGET_LINK_LIBRARIES(${PACKAGE_NAME} nct_appearance_anomaly_classifiers nct_opencv)
NOCTUAI_ADD_BENCHMARK(${PACKAGE_NAME})
