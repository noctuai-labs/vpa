SET(PROJECT_NAME nct_deepstream)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

######## Source files def
# list all the *.cpp files for project
ADD_LIBRARY(
        ${PROJECT_NAME}
        SHARED
        include/nct_deepstream/batch_buffer.hpp
        src/batch_buffer.cpp
        include/nct_deepstream/frames/frames.hpp
        src/frames/frames.cpp
        include/nct_deepstream/frames/surface_buffer.hpp
        src/frames/surface_buffer.cpp
        include/nct_deepstream/frames/transformation_params.hpp
        include/nct_deepstream/meta/meta_accessor.hpp
        src/meta/meta_accessor.cpp
        src/logging.hpp
        src/meta/nvds_custom_meta_helper.hpp
        include/nct_deepstream/meta/timestamp_retriever.hpp
        src/meta/timestamp_retriever.cpp
)

TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE include/)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ../nct-core/include ../nct-administration/include)

NOCTUAI_ADD_LIBFMT(${PROJECT_NAME})
NOCTUAI_ADD_CUDA(${PROJECT_NAME})
NOCTUAI_ADD_DEEPSTREAM(${PROJECT_NAME} nvbufsurface nvbufsurftransform nvds_meta nvdsgst_meta)

TARGET_LINK_LIBRARIES(${PROJECT_NAME} nct_core nct_opencv nct_administration)

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_LIB_INSTALL_DIR}
        COMPONENT libs-deepstream)

cpack_add_component(libs-deepstream
        DISPLAY_NAME "Noctuai deepstream helper package"
        GROUP libs-deepstream)


ADD_SUBDIRECTORY(tests)