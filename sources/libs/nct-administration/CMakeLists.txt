SET(PROJECT_NAME nct_administration)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

ADD_LIBRARY(${PROJECT_NAME}
        SHARED
        include/nct_administration/context.hpp
        include/nct_administration/stream_id_mapper.hpp
        include/nct_administration/stream_monitor.hpp
        include/nct_administration/supervisor.hpp
        src/context.cpp
        src/stream_id_mapper.cpp
        src/stream_monitor.cpp
        src/supervisor.cpp
        include/nct_administration/pipeline_manager.hpp
        src/pipeline_manager.cpp
        src/logging.hpp
        include/nct_administration/pipeline_monitor.hpp
        src/pipeline_monitor.cpp
        include/nct_administration/task_requirements.hpp
        src/task_requirements.cpp
        include/nct_administration/settings_manager.hpp
        src/settings_manager.cpp
        include/nct_administration/app_id.hpp
        src/app_id.cpp
        include/nct_administration/exceptions.hpp
        src/exceptions.cpp
        include/nct_administration/stream_reconnector.hpp
        src/stream_reconnector.cpp
        include/nct_administration/app_mode_provider.hpp
        src/stream_alive_probe.cpp
        include/nct_administration/one_app_pipeline_manager.hpp
        src/one_app_pipeline_manager.cpp
)

SET_TARGET_PROPERTIES(${PROJECT_NAME} PROPERTIES LINKER_LANGUAGE CXX)

TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC include/)
TARGET_LINK_LIBRARIES(${PROJECT_NAME} nct_core nct_communication nct_settings)

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_LIB_INSTALL_DIR}
        COMPONENT libs-administration)

cpack_add_component(libs-administration
        DISPLAY_NAME "Noctuai administration package"
        GROUP libs-administration)

ADD_SUBDIRECTORY(tests)