set(TEST_PACKAGE_NAME nct_tensorrt_tests)

project(${TEST_PACKAGE_NAME})

ADD_EXECUTABLE(
        ${TEST_PACKAGE_NAME}
        main.cpp
        cache_resolver_tests.cpp optimization_configurator_tests.cpp)

TARGET_INCLUDE_DIRECTORIES(${TEST_PACKAGE_NAME} PRIVATE ../include)
TARGET_INCLUDE_DIRECTORIES(${TEST_PACKAGE_NAME} PRIVATE ../src)

NOCTUAI_ADD_GTEST(${TEST_PACKAGE_NAME})
TARGET_LINK_LIBRARIES(${TEST_PACKAGE_NAME} nct_tensorrt nct_settings)

add_test(NAME ${TEST_PACKAGE_NAME}
        COMMAND ${TEST_PACKAGE_NAME})