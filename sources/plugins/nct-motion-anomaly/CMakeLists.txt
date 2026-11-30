SET(PROJECT_NAME noctuai_motion_anomaly)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

ADD_LIBRARY(
        ${PROJECT_NAME}
        SHARED
        include/nct_motion_anomaly/motion_anomaly_plugin.hpp
        src/motion_anomaly_plugin.cpp
        include/nct_motion_anomaly/motion_anomaly_workload.hpp
        src/motion_anomaly_workload.cpp
        src/nct_motion_anomaly.cpp
        include/nct_motion_anomaly/nct_motion_anomaly.hpp
        include/nct_motion_anomaly/settings_adapter.hpp)

TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE include/)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../../libs/nct-gstreamer/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../nct-plugin-common/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../../libs/models/nct-motion-anomaly-classifier/include)

TARGET_LINK_LIBRARIES(${PROJECT_NAME} nct_core nct_gstreamer nct_settings nct_motion_anomaly_classifier nct_plugin_common)

NOCTUAI_ADD_GSTREAMER(${PROJECT_NAME})

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_PLUGIN_INSTALL_DIR})