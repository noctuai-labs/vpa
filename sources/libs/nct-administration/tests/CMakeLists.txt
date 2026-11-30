set(TEST_PACKAGE_NAME nct_administration_tests)

project(${TEST_PACKAGE_NAME})

ADD_EXECUTABLE(
        ${TEST_PACKAGE_NAME}
        stream_id_mapper_tests.cpp
        task_requirements.cpp
        main.cpp
        app_id_provider_tests.cpp
        pipeline_manager_tests.cpp
        stream_monitor_task_tests.cpp
        pipeline_monitor_tests.cpp
        settings_manager_tests.cpp
        one_app_stream_selection_test.cpp
        one_app_stream_guardian_test.cpp
)

target_include_directories(${TEST_PACKAGE_NAME} PRIVATE ../include)

NOCTUAI_ADD_GTEST(${TEST_PACKAGE_NAME})
NOCTUAI_ADD_LIBFMT(${TEST_PACKAGE_NAME})
target_link_libraries(${TEST_PACKAGE_NAME} nct_core nct_administration nct_communication)

add_test(NAME ${TEST_PACKAGE_NAME}
        COMMAND ${TEST_PACKAGE_NAME})