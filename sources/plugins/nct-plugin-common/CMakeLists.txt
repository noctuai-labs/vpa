SET(PROJECT_NAME nct_plugin_common)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

######## Source files def
# list all the *.cpp files for project
ADD_LIBRARY(
        ${PROJECT_NAME}
        SHARED
        src/logging.hpp
        include/nct_plugin_common/inset_extractor.hpp
        src/inset_extractor.cpp
        include/nct_plugin_common/tools/square_box_transformer.hpp
        include/nct_plugin_common/analytic_settings.hpp
        include/nct_plugin_common/settings_map.hpp
        include/nct_plugin_common/asynchronous_workload_runner.hpp
        include/nct_plugin_common/synchronous_workload_runner.hpp
        src/asynchronous_workload_runner.cpp
        src/synchronous_workload_runner.cpp
        src/performance_monitoring.hpp
        src/performance_monitoring.cpp
        include/nct_plugin_common/observability/num_obj_of_interests_counter.hpp
        src/observability/num_obj_of_interests_counter.cpp)


TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE include/)
TARGET_LINK_LIBRARIES(${PROJECT_NAME}
        nct_core
        nct_opencv
        nct_communication
        nct_administration)
NOCTUAI_ADD_LIBFMT(${PROJECT_NAME})

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_LIB_INSTALL_DIR}
        COMPONENT plugin-common)

ADD_SUBDIRECTORY(tests/)