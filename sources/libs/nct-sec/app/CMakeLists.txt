SET(PROJECT_NAME nct_sec_internal)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

ADD_EXECUTABLE(
        ${PROJECT_NAME}
        src/main.cpp
        src/program_options.hpp
)

NOCTUAI_ADD_LIBFMT(${PROJECT_NAME})
NOCTUAI_ADD_BOOST(${PROJECT_NAME} boost_program_options)

TARGET_LINK_LIBRARIES(${PROJECT_NAME} nct_sec)

INSTALL(TARGETS ${PROJECT_NAME}
        DESTINATION /usr/bin/
        COMPONENT nct-sec-internal)