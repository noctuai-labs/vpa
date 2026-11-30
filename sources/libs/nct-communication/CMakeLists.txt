SET(PROJECT_NAME nct_communication)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

######## Source files def
# list all the *.cpp files for project
ADD_LIBRARY(
        ${PROJECT_NAME}
        SHARED
        include/nct_communication/broker.hpp
        include/nct_communication/heartbeat.hpp
        include/nct_communication/message.hpp
        src/broker.cpp
        include/nct_communication/stream_status.hpp
        include/nct_communication/analytics.hpp
        include/nct_communication/telemetry.hpp
        include/nct_communication/external_broker.hpp
        src/external_broker.cpp
        include/nct_communication/telemetry_builder.hpp
        src/telemetry_builder.cpp
        include/nct_communication/new_frame_saved.hpp
        include/nct_communication/observability_messages.hpp
        src/observability_messages.cpp
        src/heartbeat.cpp
        src/startup.cpp
        src/poison_pill.cpp
        src/new_frame_saved.cpp
        src/stream_status.cpp
        src/analytics.cpp
        include/nct_communication/analytic_control.hpp
        include/nct_communication/analytic_control_response.hpp
        src/analytic_control.cpp
        src/analytic_control_response.cpp
        include/nct_communication/license.hpp
        src/license.cpp
        src/license.cpp
)

TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC include/)

NOCTUAI_ADD_GSTREAMER(${PROJECT_NAME})
NOCTUAI_ADD_LIBFMT(${PROJECT_NAME})
TARGET_LINK_LIBRARIES(${PROJECT_NAME} nct_core nct_settings)
NOCTUAI_ADD_DEEPSTREAM(${PROJECT_NAME} nvdsgst_helper)

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_LIB_INSTALL_DIR}
        COMPONENT libs-communication)

cpack_add_component(libs-communication
        DISPLAY_NAME "Noctuai communication package"
        GROUP libs-communication)

ADD_SUBDIRECTORY(tests)