SET(PROJECT_NAME nct_gstreamer)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

######## Source files def
# list all the *.cpp files for project
ADD_LIBRARY(
        ${PROJECT_NAME}
        SHARED
        include/nct_gstreamer/plugin/analytic.hpp
        src/plugin/analytic.cpp
        include/nct_gstreamer/sources/src_fps.hpp
        src/sources/src_fps.cpp
        src/logging.hpp)

TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC include/)

NOCTUAI_ADD_GSTREAMER(${PROJECT_NAME})
NOCTUAI_ADD_LIBFMT(${PROJECT_NAME})
TARGET_LINK_LIBRARIES(${PROJECT_NAME} nct_core nct_deepstream nct_administration)
NOCTUAI_ADD_DEEPSTREAM(${PROJECT_NAME} nvdsgst_helper)

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_LIB_INSTALL_DIR}
        COMPONENT libs-gstreamer)

ADD_SUBDIRECTORY(tests)