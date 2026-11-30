SET(PROJECT_NAME nct_ppe_classifiers)
PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

NCT_DOWNLOAD_MODEL(
        ${CMAKE_CURRENT_SOURCE_DIR}/models
        PPE-classifier-pytorch
        ppe_classification_125.onnx
        1
        .
)
NCT_ADD_ENCRYPTED_MODEL(${PROJECT_NAME} models/ppe_classification_125.onnx models_enc/ppe_classification.onnx.enc)

ADD_LIBRARY(
        ${PROJECT_NAME}
        SHARED
        src/hat_vest_classifier/model_runner.hpp
        src/hat_vest_classifier/model_runner.cpp
        src/model_runner_factory.cpp
)

TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC include/)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ../../nct-tensorrt/include)

NOCTUAI_ADD_CUDA(${PROJECT_NAME})
NOCTUAI_ADD_DEEPSTREAM(${PROJECT_NAME})

TARGET_LINK_LIBRARIES(${PROJECT_NAME}
        nct_core
        nct_tensorrt
        nct_opencv
        nct_settings
        )

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_LIB_INSTALL_DIR}
        COMPONENT libs-ppe-classifiers)

INSTALL(DIRECTORY configuration/
        DESTINATION ${PROJECT_MODEL_LIB_CONFIG_INSTALL_DIR}/ppe
        )

INSTALL(FILES models_enc/ppe_classification.onnx.enc
        DESTINATION ${PROJECT_MODEL_BINARY_INSTALL_DIR}/ppe
        )

if (TEST_TRT_MODELS)
    ADD_SUBDIRECTORY(tests)
    ADD_SUBDIRECTORY(benchmarks)
endif (TEST_TRT_MODELS)