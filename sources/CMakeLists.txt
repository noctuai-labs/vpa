###
# This CMake is a common configuration for all the components
###
CMAKE_MINIMUM_REQUIRED(VERSION 3.18)
project(Noctuai)

option(PACKAGE_TESTS "Build the tests" OFF)
option(MEASURE_PERFORMANCE "Enable performance measurements." ON)
option(REPORT_PERFORMANCE "Report performance metrics to the broker. Enabled reporting forces performance measurements to be enabled." OFF)
option(TEST_TRT_MODELS "Enable testing of TensorRT models" OFF)
option(DOWNLOAD_MODELS "Use MLFlow to get the model files - disable ONLY in your local development env." ON)
option(ENCRYPT_MODELS "Run encryption model task - if skipped it will use cached encrypted models. Disable ONLY in your IDE." ON)
option(BUILD_NCBIR "Build additional packages - research packages from NCBiR project" OFF)
set(CMAKE_VERBOSE_MAKEFILE OFF)

SET(CMAKE_CXX_STANDARD 20)
set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

execute_process(
        COMMAND ./read_version.py
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/cmake
        COMMAND_ERROR_IS_FATAL ANY
)

include(Version)
include(cmake/CPM.cmake)

IF (CMAKE_SYSTEM_PROCESSOR MATCHES "(x86)|(X86)|(amd64)|(AMD64)")
    MESSAGE("Building project for x86")
    SET(PLATFORM_TEGRA FALSE)
    SET(CUDA_VERSION 11.8)
ELSE ()
    MESSAGE("Building project for tegra")
    SET(PLATFORM_TEGRA TRUE)
    ADD_DEFINITIONS(-DPLATFORM_TEGRA)
    SET(CUDA_VERSION 11.4)
ENDIF ()

SET(DEEPSTREAM_INCLUDE_DIRS "/opt/nvidia/deepstream/deepstream/sources/includes/")
SET(DEEPSTREAM_LIB_DIRS "/opt/nvidia/deepstream/deepstream/lib;/usr/lib/aarch64-linux-gnu/tegra/")

SET(CUDA_LIB_DIRS "/usr/local/cuda/targets/x86_64-linux/lib;/usr/local/cuda/targets/aarch64-linux/lib")
SET(CUDA_INCLUDE_DIRS "/usr/local/cuda/include")
SET(CMAKE_CUDA_COMPILER /usr/local/cuda/bin/nvcc)  # CLion complains if this is not set
SET(CMAKE_CUDA_ARCHITECTURES 50;52;60;61;70;72;75;80;86;89)

SET(COMMON_LINKER_FLAGS "-ldl -pthread -Wl,-no-undefined -Wl,--as-needed")
SET(CUDA_LINKER_FLAGS "-lcudart")

SET(CMAKE_INSTALL_PREFIX ${CMAKE_CURRENT_SOURCE_DIR})

SET(PROJECT_INSTALL_DIR "/opt/noctuai")
SET(PROJECT_LIB_INSTALL_DIR "${PROJECT_INSTALL_DIR}/lib")
SET(PROJECT_BIN_INSTALL_DIR "${PROJECT_INSTALL_DIR}/bin")
SET(PROJECT_PLUGIN_INSTALL_DIR "${PROJECT_INSTALL_DIR}/gst-plugins")
SET(PROJECT_LIB_CONFIG_INSTALL_DIR "${PROJECT_INSTALL_DIR}/config")
SET(PROJECT_PLUGIN_CONFIG_INSTALL_DIR "${PROJECT_INSTALL_DIR}/config/plugins")
SET(PROJECT_MODEL_LIB_CONFIG_INSTALL_DIR "${PROJECT_LIB_CONFIG_INSTALL_DIR}/models")
SET(PROJECT_MODEL_BINARY_INSTALL_DIR "${PROJECT_INSTALL_DIR}/models")

ADD_DEFINITIONS(-DPLUGIN_CONFIG_INSTALL_DIR=\"${PROJECT_PLUGIN_CONFIG_INSTALL_DIR}\")
ADD_DEFINITIONS(-DMODEL_BINARY_INSTALL_DIR=\"${PROJECT_MODEL_BINARY_INSTALL_DIR}\")
ADD_DEFINITIONS(-DMODEL_LIB_CONFIG_INSTALL_DIR=\"${PROJECT_MODEL_LIB_CONFIG_INSTALL_DIR}\")


ADD_DEFINITIONS(-DDS_VERSION=\"6.2\")
ADD_DEFINITIONS(-DPIPELINE_PROCESSING_WIDTH=1920)
ADD_DEFINITIONS(-DPIPELINE_PROCESSING_HEIGHT=1080)
ADD_DEFINITIONS(-DPIPELINE_MAX_BATCH_SIZE=40)
SET(CMAKE_BUILD_TYPE RelWithDebInfo)
SET(CMAKE_EXPORT_COMPILE_COMMANDS ON)
ADD_DEFINITIONS(-DMEASURE_TIME)
ADD_DEFINITIONS(-DDUMMY_STREAM_ID=\"ignore-me\")
ADD_DEFINITIONS(-DPROJECT_VPA_VERSION=\"${PROJECT_VERSION}\")

CPMAddPackage(
        NAME magic_enum
        GITHUB_REPOSITORY Neargye/magic_enum
        GIT_TAG v0.8.2
)

CPMAddPackage(
        NAME fmt
        GITHUB_REPOSITORY fmtlib/fmt
        GIT_TAG 7.0.0
        OPTIONS
        "CMAKE_POSITION_INDEPENDENT_CODE ON"
        "FMT_HEADER_ONLY OFF"
)

CPMAddPackage(
        NAME sdplog
        GITHUB_REPOSITORY gabime/spdlog
        GIT_TAG v1.9.0
        OPTIONS
        "CMAKE_POSITION_INDEPENDENT_CODE ON"
)

CPMAddPackage(
        NAME date
        GITHUB_REPOSITORY HowardHinnant/date
        GIT_TAG v3.0.1
        OPTIONS
        "BUILD_TZ_LIB ON"
        "USE_SYSTEM_TZ_DB ON"
)

CPMAddPackage(
        NAME boost
        VERSION 1.82.0
        GITHUB_REPOSITORY "boostorg/boost"
        GIT_TAG "boost-1.82.0"
        OPTIONS
        "CMAKE_POSITION_INDEPENDENT_CODE ON"
)

CPMAddPackage(
        NAME googlebenchmark
        GITHUB_REPOSITORY google/benchmark
        VERSION 1.5.2
        OPTIONS "BENCHMARK_ENABLE_TESTING Off"
)

CPMAddPackage(
        NAME googletest
        GITHUB_REPOSITORY google/googletest
        GIT_TAG release-1.11.0
)

CPMAddPackage(
        NAME clipper
        VERSION 1.2.2
        GITHUB_REPOSITORY "AngusJohnson/Clipper2"
        GIT_TAG "Clipper2_1.2.2"
)

if (clipper_ADDED)
    set(CLIPPER2_UTILS ON)
    set(CLIPPER2_EXAMPLES OFF)
    set(CLIPPER2_TESTS OFF)
    set(USE_EXTERNAL_GTEST ON)
    add_subdirectory(${clipper_SOURCE_DIR}/CPP _deps/clipper-build)
endif ()

if (REPORT_PERFORMANCE)
    SET(MEASURE_PERFORMANCE ON)
    ADD_DEFINITIONS(-DREPORT_PERFORMANCE)
endif (REPORT_PERFORMANCE)

if (MEASURE_PERFORMANCE)
    ADD_DEFINITIONS(-DMEASURE_PERFORMANCE)
endif (MEASURE_PERFORMANCE)

### TODO: Remove bellow lines - they are adding hidden dependencies (they should be configured only for targets that are using them)
LINK_DIRECTORIES(${DEEPSTREAM_LIB_DIRS})
LINK_DIRECTORIES(${CUDA_LIB_DIRS})
LINK_DIRECTORIES(${PROJECT_LIB_INSTALL_DIR})
LINK_DIRECTORIES(${GTEST_LIB_DIRS})

FIND_PACKAGE(PkgConfig)
FIND_PACKAGE(CUDA REQUIRED)
FIND_PACKAGE(OpenSSL REQUIRED)

PKG_CHECK_MODULES(GST REQUIRED gstreamer-1.0>=1.4
        gstreamer-sdp-1.0>=1.4
        gstreamer-video-1.0>=1.4
        gstreamer-app-1.0>=1.4)


FUNCTION(NOCTUAI_ADD_LIBFMT target)
    TARGET_LINK_LIBRARIES(${target} fmt::fmt)
ENDFUNCTION()

MACRO(NOCTUAI_ADD_BOOST target)
    SET(Boost_USE_STATIC_LIBS ON)  # only find static libs
    SET(Boost_USE_DEBUG_LIBS OFF) # ignore debug libs and
    SET(Boost_USE_RELEASE_LIBS ON)  # only find release libs
    SET(Boost_USE_MULTITHREADED ON)
    SET(Boost_USE_STATIC_RUNTIME OFF)

    TARGET_LINK_LIBRARIES(${target} ${ARGN})
ENDMACRO()

MACRO(NOCTUAI_ADD_OPENSSL target)
    FIND_PACKAGE(OpenSSL REQUIRED)
    TARGET_INCLUDE_DIRECTORIES(${target} PUBLIC ${OPENSSL_INCLUDE_DIR})
    TARGET_LINK_LIBRARIES(${target} ${OPENSSL_LIBRARIES})
ENDMACRO()

MACRO(NOCTUAI_ADD_BENCHMARK target)
    target_link_libraries(${target} benchmark benchmark_main)
ENDMACRO()

MACRO(NOCTUAI_ADD_DEEPSTREAM target)
    TARGET_INCLUDE_DIRECTORIES(${target} PUBLIC ${DEEPSTREAM_INCLUDE_DIRS})
    TARGET_LINK_LIBRARIES(${target} ${ARGN})
ENDMACRO()

MACRO(NOCTUAI_ADD_CUDA target)
    TARGET_INCLUDE_DIRECTORIES(${target} PUBLIC ${CUDA_INCLUDE_DIRS})
    TARGET_LINK_LIBRARIES(${target} ${CUDA_LINKER_FLAGS})
ENDMACRO()

MACRO(NOCTUAI_ADD_GTEST target)
    TARGET_INCLUDE_DIRECTORIES(${target} PRIVATE ${GTEST_INCLUDE_DIRS})
    TARGET_LINK_LIBRARIES(${target} gtest gmock gtest_main)

    IF (NOT ${PLATFORM_TEGRA})
        INCLUDE(GoogleTest)
        GTEST_DISCOVER_TESTS(${target} DISCOVERY_TIMEOUT 30)
    ENDIF ()
ENDMACRO()

MACRO(NOCTUAI_ADD_GSTREAMER target)
    TARGET_INCLUDE_DIRECTORIES(${target} PRIVATE ${GST_INCLUDE_DIRS})
    TARGET_LINK_LIBRARIES(${target} ${GST_LIBRARIES})
ENDMACRO()

MACRO(NCT_DOWNLOAD_MODEL work_dir model_name registry_path version output_dir)
    if (DOWNLOAD_MODELS)
        execute_process(COMMAND mkdir -p ${work_dir})
        message("Downloading model... ${model_name}")
        execute_process(
                COMMAND ${CMAKE_SOURCE_DIR}/scripts/download_model.py ${model_name} ${registry_path} ${version} ${output_dir}
                WORKING_DIRECTORY ${work_dir}
                COMMAND_ERROR_IS_FATAL ANY
        )
    else ()
        message("Downloading model... ${model_name} skipped")
    endif ()
ENDMACRO()

MACRO(NOCTUAI_ADD_LIBTORCH target)
    TARGET_INCLUDE_DIRECTORIES(${target} PUBLIC ${TORCH_INCLUDE_DIRS})
    TARGET_LINK_LIBRARIES(${target} "${TORCH_LIBRARIES}")
ENDMACRO()

MACRO(NCT_DEFINE_ASSET_TEST_DIR target test_asset_dir)
    TARGET_COMPILE_DEFINITIONS(${target} PUBLIC ASSETS_ABSOLUTE_DIR=\"${CMAKE_CURRENT_SOURCE_DIR}/${test_asset_dir}\")
ENDMACRO()

# Supress boost internal deprecation warnings  (from original boost code)
ADD_DEFINITIONS("-DBOOST_ALLOW_DEPRECATED_HEADERS")
ADD_DEFINITIONS("-DBOOST_BIND_GLOBAL_PLACEHOLDERS")

### TODO: Remove bellow lines - they are adding hidden dependencies (they should be configured only for targets that are using them)
INCLUDE_DIRECTORIES(libs/noctuai-frame/include/)
INCLUDE_DIRECTORIES(libs/nct-gstreamer/include/)
INCLUDE_DIRECTORIES(libs/noctuai-image-preprocessor/include/)
INCLUDE_DIRECTORIES(libs/noctuai-trt-model/include/)
INCLUDE_DIRECTORIES(libs/noctuai-trt-tensor/include/)
INCLUDE_DIRECTORIES(libs/nct-deepstream/include/)
INCLUDE_DIRECTORIES(libs/nct-core/include/)
INCLUDE_DIRECTORIES(libs/nct-settings/include/)
INCLUDE_DIRECTORIES(libs/noctuai-communication/include/data-structs)
INCLUDE_DIRECTORIES(libs/noctuai-communication/include/interfaces)
INCLUDE_DIRECTORIES(libs/nct-administration/include/)
INCLUDE_DIRECTORIES(libs/nct-kafka/include/)
INCLUDE_DIRECTORIES(libs/nct-communication/include/)
INCLUDE_DIRECTORIES(libs/nct-json/include/)
INCLUDE_DIRECTORIES(libs/nct-sec/include/)

INCLUDE_DIRECTORIES(${magic_enum_SOURCE_DIR}/include)
INCLUDE_DIRECTORIES(${date_SOURCE_DIR}/include)
INCLUDE_DIRECTORIES(${boost_SOURCE_DIR}/include)
INCLUDE_DIRECTORIES(${fmt_SOURCE_DIR}/include)
INCLUDE_DIRECTORIES(${googletest_SOURCE_DIR}/include)
INCLUDE_DIRECTORIES(${googlebenchmark_SOURCE_DIR}/include)
INCLUDE_DIRECTORIES(${spdlog_SOURCE_DIR}/include)
INCLUDE_DIRECTORIES(${clipper_SOURCE_DIR}/CPP/Clipper2Lib/include)

INCLUDE_DIRECTORIES(${GST_INCLUDE_DIRS})
LINK_LIBRARIES(${COMMON_LINKER_FLAGS})

enable_testing()

include(Packing)

ADD_SUBDIRECTORY(libs)
ADD_SUBDIRECTORY(plugins)
ADD_SUBDIRECTORY(apps)
