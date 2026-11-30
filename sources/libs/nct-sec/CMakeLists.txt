SET(PROJECT_NAME nct_sec)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

######## Source files def
# list all the *.cpp files for project
ADD_LIBRARY(
        ${PROJECT_NAME}
        SHARED
        include/nct_sec/encrypt.hpp
        include/nct_sec/blob_scrambler.hpp
        include/nct_sec/app_io.hpp
        src/aes_encrypt.cpp
        src/blob_scrambler.cpp
        src/logging.hpp
        src/app_io.cpp
)

TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ../nct-core/include)

TARGET_LINK_LIBRARIES(${PROJECT_NAME} nct_core)

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_LIB_INSTALL_DIR}
        COMPONENT libs-sec)

INSTALL(FILES resources/secret
        DESTINATION ${PROJECT_INSTALL_DIR}
        COMPONENT libs-sec)


cpack_add_component(libs-sec
        DISPLAY_NAME "Noctuai security package"
        GROUP libs-sec)

ADD_SUBDIRECTORY(tests)
ADD_SUBDIRECTORY(app)