SET(PROJECT_NAME nct_appearance_anomaly_classifiers)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

NCT_DOWNLOAD_MODEL(
        ${CMAKE_CURRENT_SOURCE_DIR}/models
        AppearanceAnomaly
        models/appearance_anomaly_export/onnx/combined_mbv2_embedding_kmeans.onnx
        1
        .
)

NCT_ADD_ENCRYPTED_MODEL(${PROJECT_NAME} models/combined_mbv2_embedding_kmeans.onnx models_enc/combined_mbv2_embedding_kmeans.onnx.enc)

ADD_LIBRARY(
        ${PROJECT_NAME}
        SHARED
        src/score_predictor.cpp
        src/model_runner_factory.cpp
)

TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC include/)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ../../nct-core/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ../../nct-opencv/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ../../nct-tensorrt/include)

NOCTUAI_ADD_CUDA(${PROJECT_NAME})
NOCTUAI_ADD_DEEPSTREAM(${PROJECT_NAME})

TARGET_LINK_LIBRARIES(${PROJECT_NAME} nct_core nct_deepstream nct_tensorrt nct_opencv nct_settings)

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_LIB_INSTALL_DIR})

INSTALL(FILES models_enc/combined_mbv2_embedding_kmeans.onnx.enc
        DESTINATION ${PROJECT_MODEL_BINARY_INSTALL_DIR}/appearance-anomaly)

INSTALL(FILES configuration/mobilenetv2.json
        DESTINATION ${PROJECT_MODEL_LIB_CONFIG_INSTALL_DIR}/appearance-anomaly)

if (TEST_TRT_MODELS)
    ADD_SUBDIRECTORY(tests)
    ADD_SUBDIRECTORY(benchmarks)
endif (TEST_TRT_MODELS)