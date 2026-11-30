SET(PROJECT_NAME noctuai_pose_estimation)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)
OPTION(CUDA_USE_STATIC_CUDA_RUNTIME OFF)

ADD_LIBRARY(
        ${PROJECT_NAME}
        SHARED
        include/nct_pose_estimation.hpp
        include/pose_estimation_plugin.hpp
        include/pose_estimation_workload.hpp
        include/settings_adapter.hpp
        src/nct_pose_estimation.cpp
        src/pose_estimation_plugin.cpp
        src/pose_estimation_workload.cpp
)

TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE include/)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../../libs/nct-gstreamer/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../nct-plugin-common/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../nct-pose-estimation/include)

TARGET_LINK_LIBRARIES(${PROJECT_NAME}
        nct_pose_estimators
        nct_gstreamer
        nct_plugin_common
        nct_settings
)

NOCTUAI_ADD_GSTREAMER(${PROJECT_NAME})

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_PLUGIN_INSTALL_DIR})

