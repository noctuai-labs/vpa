SET(PROJECT_NAME noctuai_flareinspection)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)
OPTION(CUDA_USE_STATIC_CUDA_RUNTIME OFF)

######## Source files def
# list all the *.cpp files for project
ADD_LIBRARY(
        ${PROJECT_NAME}
        SHARED
        include/nct_flareinspection/nct_flareinspection.hpp
        include/nct_flareinspection/settings_adapter.hpp
        include/nct_flareinspection/flareinspection_plugin.hpp
        include/nct_flareinspection/flareinspection_plugin.hpp
        src/nct_flareinspection.cpp
        src/flareinspection_workload.cpp
        src/flareinspection_plugin.cpp
)


######## Tensorrt CUDA plugins
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE include/)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../nct-plugin-common/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../../libs/models/nct-detectors/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../../libs/nct-gstreamer/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../../libs/nct-opencv/include)

TARGET_LINK_LIBRARIES(${PROJECT_NAME}
        nct_core
        nct_detectors
        nct_gstreamer
        nct_opencv
        nct_settings
        nct_plugin_common
        nct_communication
)

NOCTUAI_ADD_GSTREAMER(${PROJECT_NAME})
NOCTUAI_ADD_LIBFMT(${PROJECT_NAME})
NOCTUAI_ADD_DEEPSTREAM(${PROJECT_NAME} nvdsgst_helper)

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_PLUGIN_INSTALL_DIR})