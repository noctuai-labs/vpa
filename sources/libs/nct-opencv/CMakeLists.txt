SET(PROJECT_NAME nct_opencv)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

ADD_LIBRARY(${PROJECT_NAME}
        SHARED
        include/nct_opencv/frames/frames.hpp
        src/frames/frames.cpp
        include/nct_opencv/frames/transformers/resizer.hpp
        src/frames/transformers/resizer.cpp
        include/nct_opencv/frames/transformers/extractor.hpp
        src/frames/transformers/extractor.cpp
        include/nct_opencv/frames/transformers/color_transformer.hpp
        src/frames/transformers/color_transformer.cpp
        include/nct_opencv/frames/transformers/mosaicer.hpp
        src/frames/transformers/mosaicer.cpp
        )

SET_TARGET_PROPERTIES(${PROJECT_NAME} PROPERTIES LINKER_LANGUAGE CXX)

TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC include/)

FIND_PACKAGE(OpenCV REQUIRED)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ${OpenCV_INCLUDE_DIRS})
TARGET_LINK_LIBRARIES(${PROJECT_NAME} ${OpenCV_LIBS})

NOCTUAI_ADD_LIBFMT(${PROJECT_NAME})
TARGET_LINK_LIBRARIES(${PROJECT_NAME} nct_core tbb)

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_LIB_INSTALL_DIR})

ADD_SUBDIRECTORY(tests)
ADD_SUBDIRECTORY(benchmarks)