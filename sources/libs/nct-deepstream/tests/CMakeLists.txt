set(TEST_PACKAGE_NAME nct_deepstream_tests)

project(${TEST_PACKAGE_NAME})

ADD_EXECUTABLE(
        ${TEST_PACKAGE_NAME}
        main.cpp
        test_buffer_provider.hpp meta_accessor_tests.cpp)

NOCTUAI_ADD_GTEST(${TEST_PACKAGE_NAME})
TARGET_LINK_LIBRARIES(${TEST_PACKAGE_NAME} nct_deepstream)

add_test(NAME ${TEST_PACKAGE_NAME}
        COMMAND ${TEST_PACKAGE_NAME})