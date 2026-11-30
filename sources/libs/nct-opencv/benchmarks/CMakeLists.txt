set(TEST_PACKAGE_NAME nct_opencv_benchmarks)

project(${TEST_PACKAGE_NAME})

ADD_EXECUTABLE(
        ${TEST_PACKAGE_NAME}
        jpeg_save.cpp
)

target_include_directories(${TEST_PACKAGE_NAME} PRIVATE ../include)

TARGET_LINK_LIBRARIES(${TEST_PACKAGE_NAME} nct_opencv)
NOCTUAI_ADD_BENCHMARK(${TEST_PACKAGE_NAME})
