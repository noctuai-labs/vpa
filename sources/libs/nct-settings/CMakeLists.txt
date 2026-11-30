SET(PROJECT_NAME nct_settings)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

ADD_LIBRARY(${PROJECT_NAME}
        SHARED
        include/nct_settings/settings.hpp
        include/nct_settings/processing.hpp
        include/nct_settings/sinks.hpp
        src/sinks.cpp
        include/nct_settings/analytics/module.hpp
        include/nct_settings/analytics/detector.hpp
        include/nct_settings/analytics/firesmoke.hpp
        include/nct_settings/analytics/flareinspection.hpp
        include/nct_settings/analytics/intruderdetection.hpp
        include/nct_settings/analytics/ppe.hpp
        include/nct_settings/analytics/model.hpp
        src/model.cpp
        include/nct_settings/analytics/falldetection.hpp
        include/nct_settings/analytics/pose_estimation.hpp
        include/nct_settings/analytics/action_classification.hpp
        include/nct_settings/stream_timeouts.hpp
        include/nct_settings/analytics.hpp
        src/analytics.cpp
        include/nct_settings/analytics/motion_anomaly.hpp
        include/nct_settings/analytics/bed_exit.hpp
        )

SET_TARGET_PROPERTIES(${PROJECT_NAME} PROPERTIES LINKER_LANGUAGE CXX)

TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC include/)
TARGET_LINK_LIBRARIES(${PROJECT_NAME} PUBLIC nct_core)

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_LIB_INSTALL_DIR}
        COMPONENT libs-settings)

cpack_add_component(libs-settings
        DISPLAY_NAME "Noctuai settings package"
        GROUP libs-settings)

ADD_SUBDIRECTORY(tests)