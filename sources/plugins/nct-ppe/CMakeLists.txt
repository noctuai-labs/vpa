SET(PROJECT_NAME noctuai_ppe)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)
OPTION(CUDA_USE_STATIC_CUDA_RUNTIME OFF)

ADD_LIBRARY(
        ${PROJECT_NAME}
        SHARED
        src/ppe_results_interpreter.cpp
        src/ppe_filter.cpp
        src/ppe_workload.cpp
        src/ppe_plugin.cpp
        src/nct_ppe.cpp
        src/tools/coditional_crop.cpp
)

######## Tensorrt CUDA plugins
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE include/)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../../libs/models/nct-detectors/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../../libs/models/nct-ppe-classifier/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../../libs/nct-gstreamer/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../nct-plugin-common/include)

TARGET_LINK_LIBRARIES(${PROJECT_NAME}
        nct_communication
        nct_ppe_classifiers
        nct_gstreamer
        nct_plugin_common
        nct_settings
)

NOCTUAI_ADD_GSTREAMER(${PROJECT_NAME})

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_PLUGIN_INSTALL_DIR})

ADD_SUBDIRECTORY(tests/)