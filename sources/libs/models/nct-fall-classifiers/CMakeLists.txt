SET(PROJECT_NAME nct_fall_classifiers)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)


NCT_DOWNLOAD_MODEL(
        ${CMAKE_CURRENT_SOURCE_DIR}/models
        FallClassifier
        models/efficientnet_v2_b0_with_iter5_fp16/exports/onnx/efficientnet_v2_b0_with_iter5_fp16.onnx
        2
        .
)
NCT_ADD_ENCRYPTED_MODEL(${PROJECT_NAME} models/efficientnet_v2_b0_with_iter5_fp16.onnx models_enc/efficientnet_v2_b0_with_iter5_fp16.onnx.enc)

NCT_DOWNLOAD_MODEL(
        ${CMAKE_CURRENT_SOURCE_DIR}/models
        FallClassifier_milestone-hospital
        best/onnx/DVC-v2+szpital-v2+Milestone_basic_real+COCO.onnx
        1
        .
)
NCT_ADD_ENCRYPTED_MODEL(${PROJECT_NAME} models/DVC-v2+szpital-v2+Milestone_basic_real+COCO.onnx models_enc/DVC-v2+szpital-v2+Milestone_basic_real+COCO.onnx.enc)

######## Source files def
# list all the *.cpp files for project
ADD_LIBRARY(
        ${PROJECT_NAME}
        SHARED
        include/nct_fall_classifiers/fall_model_factories.hpp
        src/fall_model_factories.cpp
        src/binary_classifier.hpp
        src/binary_classifier.cpp
        include/nct_fall_classifiers/variants.hpp src/logging.hpp)

TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC include/)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ../../nct-core/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ../../nct-tensorrt/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ../../nct-opencv/include)

NOCTUAI_ADD_CUDA(${PROJECT_NAME})
NOCTUAI_ADD_DEEPSTREAM(${PROJECT_NAME})

TARGET_LINK_LIBRARIES(${PROJECT_NAME} nct_core nct_deepstream nct_tensorrt nct_opencv nct_settings)

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_LIB_INSTALL_DIR})

INSTALL(FILES 
        models_enc/efficientnet_v2_b0_with_iter5_fp16.onnx.enc
        DESTINATION ${PROJECT_MODEL_BINARY_INSTALL_DIR}/fall-classifiers/)

INSTALL(FILES 
        models_enc/DVC-v2+szpital-v2+Milestone_basic_real+COCO.onnx.enc
        DESTINATION ${PROJECT_MODEL_BINARY_INSTALL_DIR}/fall-classifiers/healthcare)

INSTALL(DIRECTORY configuration/
        DESTINATION ${PROJECT_MODEL_LIB_CONFIG_INSTALL_DIR}/fall-classifiers)

if (TEST_TRT_MODELS)
    ADD_SUBDIRECTORY(tests)
    ADD_SUBDIRECTORY(benchmarks)
endif (TEST_TRT_MODELS)