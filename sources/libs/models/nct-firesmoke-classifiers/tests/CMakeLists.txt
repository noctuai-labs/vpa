set(TEST_PACKAGE_NAME efficientnet_b1_model_tests)

project(${TEST_PACKAGE_NAME})

ADD_EXECUTABLE(
        ${TEST_PACKAGE_NAME}
        main.cpp
        cams_model_runner_tests.cpp
        cam_box_cutter_tests.cpp
        firesmoke_classifier_tests.cpp
        cams_model_instance_tests.cpp
)

NOCTUAI_ADD_GTEST(${TEST_PACKAGE_NAME})
NCT_DEFINE_ASSET_TEST_DIR(${TEST_PACKAGE_NAME} assets)

TARGET_INCLUDE_DIRECTORIES(${TEST_PACKAGE_NAME} PRIVATE ../include)
TARGET_LINK_LIBRARIES(${TEST_PACKAGE_NAME} nct_firesmoke_classifiers nct_core)

add_test(NAME ${TEST_PACKAGE_NAME}
        COMMAND ${TEST_PACKAGE_NAME})