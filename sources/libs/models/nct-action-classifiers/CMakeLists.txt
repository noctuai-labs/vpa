SET(PROJECT_NAME nct_action_classifiers)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

NCT_DOWNLOAD_MODEL(
        ${CMAKE_CURRENT_SOURCE_DIR}/models
        STGCN
        models/st_gcn.onnx
        2
        .
)

NCT_ADD_ENCRYPTED_MODEL(${PROJECT_NAME} models/st_gcn.onnx models_enc/st_gcn.onnx.enc)

ADD_LIBRARY(
        ${PROJECT_NAME}
        SHARED
        include/nct_action_classifiers/model_factory.hpp
        src/model_factory.cpp
        src/st_gcn.cpp
        include/nct_action_classifiers/st_gcn.hpp
        include/nct_action_classifiers/preprocessing/sequence_normalizer.hpp
        src/preprocessing/sequence_normalizer.cpp
        include/nct_action_classifiers/postprocessing/confidence_extractor.hpp
        src/postprocessing/confidence_extractor.cpp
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

INSTALL(FILES models_enc/st_gcn.onnx.enc
        DESTINATION ${PROJECT_MODEL_BINARY_INSTALL_DIR}/action-classifiers)

INSTALL(FILES configuration/st_gcn.json
        DESTINATION ${PROJECT_MODEL_LIB_CONFIG_INSTALL_DIR}/action-classifiers)

if (TEST_TRT_MODELS)
ADD_SUBDIRECTORY(tests)
ADD_SUBDIRECTORY(benchmarks)
endif (TEST_TRT_MODELS)