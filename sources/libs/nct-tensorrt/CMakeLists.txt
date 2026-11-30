SET(PROJECT_NAME nct_tensorrt)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

######## Source files def
# list all the *.cpp files for project
ADD_LIBRARY(
        ${PROJECT_NAME}
        SHARED
        include/nct_tensorrt/dynamic_trt_engine.hpp
        src/dynamic_trt_engine.cpp
        src/logger.h
        src/logger.cpp
        src/logging.h
        include/nct_tensorrt/dynamic_batch_model_instance.hpp
        src/dynamic_batch_model_instance.cpp
        src/cache_resolver.hpp
        src/cache_resolver.cpp
        include/nct_tensorrt/optimization_configurator.hpp
        src/optimization_configurator.cpp
        include/nct_tensorrt/dynamic_profile_selector.hpp
        include/nct_tensorrt/model_instance_factory.hpp src/model_instance_factory.cpp)

TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ../nct-core/include)

NOCTUAI_ADD_CUDA(${PROJECT_NAME})

TARGET_LINK_LIBRARIES(${PROJECT_NAME} nct_core nct_settings nct_sec nvinfer nvinfer_plugin nvonnxparser)

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_LIB_INSTALL_DIR}
        COMPONENT libs-tensorrt)

cpack_add_component(libs-tensorrt
        DISPLAY_NAME "Noctuai tensorrt helper package"
        GROUP libs-tensorrt)

ADD_SUBDIRECTORY(tests)