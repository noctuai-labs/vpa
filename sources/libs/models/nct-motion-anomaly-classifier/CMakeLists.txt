SET(PROJECT_NAME nct_motion_anomaly_classifier)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

ADD_LIBRARY(
        ${PROJECT_NAME}
        SHARED
        include/nct_motion_anomaly_classifier/model_runner_factory.hpp
        src/model_runner_factory.cpp
        include/nct_motion_anomaly_classifier/motion_anomaly_detector.hpp
        src/motion_anomaly_detector.cpp
        include/nct_motion_anomaly_classifier/standard_scaler.hpp
        src/standard_scaler.cpp
        include/nct_motion_anomaly_classifier/data_structs.hpp
        include/nct_motion_anomaly_classifier/cluster_model.hpp
)

TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC include/)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ../../nct-core/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ../../nct-opencv/include)

TARGET_LINK_LIBRARIES(${PROJECT_NAME} nct_core nct_opencv nct_settings nct_json)

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_LIB_INSTALL_DIR})


if (TEST_TRT_MODELS)
    ADD_SUBDIRECTORY(tests)
endif (TEST_TRT_MODELS)
