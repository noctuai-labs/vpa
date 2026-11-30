SET(PROJECT_NAME noctuai_action_classification)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)
OPTION(CUDA_USE_STATIC_CUDA_RUNTIME OFF)

######## Source files def
# list all the *.cpp files for project
ADD_LIBRARY(
        ${PROJECT_NAME}
        SHARED
        include/nct_action_classification/action_classification_plugin.hpp
        include/nct_action_classification/action_classification_workload.hpp
        include/nct_action_classification/settings_adapter.hpp
        include/nct_action_classification/nct_action_classification.hpp
        src/nct_action_classification.cpp
        src/action_classification_workload.cpp
        src/action_classification_plugin.cpp
        include/nct_action_classification/sequences_cache.hpp include/nct_action_classification/smoothing.hpp)

######## Tensorrt CUDA plugins
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE include/)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../../libs/models/nct-action-classifiers/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../../libs/nct-gstreamer/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../nct-plugin-common/include)

TARGET_LINK_LIBRARIES(${PROJECT_NAME}
        nct_core
        nct_gstreamer
        nct_settings
        nct_action_classifiers
        nct_plugin_common)

NOCTUAI_ADD_GSTREAMER(${PROJECT_NAME})
NOCTUAI_ADD_LIBFMT(${PROJECT_NAME})
NOCTUAI_ADD_DEEPSTREAM(${PROJECT_NAME} nvdsgst_helper)

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_PLUGIN_INSTALL_DIR})