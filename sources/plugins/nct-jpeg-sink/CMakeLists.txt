SET(PROJECT_NAME noctuai_jpeg_sink)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)
OPTION(CUDA_USE_STATIC_CUDA_RUNTIME OFF)

######## Source files def
# list all the *.cpp files for project
ADD_LIBRARY(
        ${PROJECT_NAME}
        SHARED
        include/nct_jpeg_sink/jpeg_sink_plugin.hpp
        include/nct_jpeg_sink/jpeg_sink_workload.hpp
        include/nct_jpeg_sink/nct_jpeg_sink.hpp
        src/nct_jpeg_sink.cpp
        src/jpeg_sink_workload.cpp
        src/jpeg_sink_plugin.cpp
)


######## Tensorrt CUDA plugins
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE include/)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../../libs/models/nct-firesmoke-classifiers/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../../libs/nct-gstreamer/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE ../nct-plugin-common/include)

TARGET_LINK_LIBRARIES(${PROJECT_NAME}
        nct_administration
        nct_core
        nct_gstreamer
        nct_opencv
        nct_plugin_common
        )

NOCTUAI_ADD_GSTREAMER(${PROJECT_NAME})
NOCTUAI_ADD_LIBFMT(${PROJECT_NAME})

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_PLUGIN_INSTALL_DIR}
        COMPONENT plugin-jpeg-sink)

cpack_add_component(plugin-jpeg-sink
        DISPLAY_NAME "Plugin JPEG sink"
        GROUP plugin-jpeg-sinks)