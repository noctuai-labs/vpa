SET(PROJECT_NAME noctuai_appearance_anomaly)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

ADD_LIBRARY(
        ${PROJECT_NAME}
        SHARED
        src/nct_appearance_anomaly.cpp
        src/plugin.cpp
        src/workload.cpp
        src/results_interpreter.cpp
        src/smoothing.cpp
)

######## Tensorrt CUDA plugins
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE include/)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../../libs/models/nct-detectors/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../../libs/models/nct-appearance-anomaly-classifier/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../../libs/nct-gstreamer/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../nct-plugin-common/include)

TARGET_LINK_LIBRARIES(${PROJECT_NAME}
        nct_appearance_anomaly_classifiers
        nct_gstreamer
        nct_plugin_common
        nct_settings)

NOCTUAI_ADD_GSTREAMER(${PROJECT_NAME})

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_PLUGIN_INSTALL_DIR})
