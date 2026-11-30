SET(PROJECT_NAME nct_firesmoke_classifiers)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

#NCT_DOWNLOAD_MODEL(
#        ${CMAKE_CURRENT_SOURCE_DIR}/models/tunnels
#        TunelsModelIteration3
#        model_soup_0.25_x_epoch_107_0.25_x_epoch_110_0.25_x_epoch_107_0.25_x_epoch_111.onnx
#        1
#        .
#)
#
#NCT_ADD_ENCRYPTED_MODEL(
#        ${PROJECT_NAME} models/tunnels/model_soup_0.25_x_epoch_107_0.25_x_epoch_110_0.25_x_epoch_107_0.25_x_epoch_111.onnx
#        models_enc/tunnels/model_soup_0.25_x_epoch_107_0.25_x_epoch_110_0.25_x_epoch_107_0.25_x_epoch_111.onnx.enc)

SET(STANDARD_MODEL_VERSION "2")
NCT_DOWNLOAD_MODEL(
        ${CMAKE_CURRENT_SOURCE_DIR}/models/standard
        FireAndSmokeTF
        models/efficient_net_v2_bst_loss/p2/exports/onnx/last/fire-smoke-cams-classifier.onnx
        ${STANDARD_MODEL_VERSION}
        .
)
NCT_ADD_ENCRYPTED_MODEL(${PROJECT_NAME} models/standard/fire-smoke-cams-classifier.onnx models_enc/standard/fire-smoke-cams-classifier.onnx.enc)

NCT_DOWNLOAD_MODEL(
        ${CMAKE_CURRENT_SOURCE_DIR}/models/standard
        FireAndSmokeTF
        models/efficient_net_v2_bst_loss/p2/exports/onnx/last/fire-smoke-classifier.onnx
        ${STANDARD_MODEL_VERSION}
        .
)
NCT_ADD_ENCRYPTED_MODEL(${PROJECT_NAME} models/standard/fire-smoke-classifier.onnx models_enc/standard/fire-smoke-classifier.onnx.enc)

#NCT_DOWNLOAD_MODEL(
#        ${CMAKE_CURRENT_SOURCE_DIR}/models/wildfire
#        FireSmoke_Classifier
#        artifacts/wildfire_cls.onnx
#        3
#        .
#)
#
#NCT_ADD_ENCRYPTED_MODEL(${PROJECT_NAME} models/wildfire/wildfire_cls.onnx models_enc/wildfire/wildfire_cls.onnx.enc)

######## Source files def
# list all the *.cpp files for project
ADD_LIBRARY(
        ${PROJECT_NAME}
        SHARED
        src/efficientnet_b1/model_runner.hpp
        src/efficientnet_b1/model_runner.cpp
        src/efficientnet_b1/model_properties.hpp
        src/efficientnet_b1/cams_model_runner.cpp
        src/efficientnet_b1/tools/cam_box_cutter.cpp
        include/nct_firesmoke_classifers/variants.hpp
        include/nct_firesmoke_classifers/model_factories.hpp
        include/nct_firesmoke_classifers/utils/firesmoke_filter.hpp
        include/nct_firesmoke_classifers/utils/firesmoke_interpreter.hpp
        src/model_factories.cpp src/logging.hpp)

TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC include/)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ../../nct-core/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ../../nct-tensorrt/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ../../nct-opencv/include)

NOCTUAI_ADD_CUDA(${PROJECT_NAME})
NOCTUAI_ADD_DEEPSTREAM(${PROJECT_NAME})

TARGET_LINK_LIBRARIES(${PROJECT_NAME}
        nct_core
        nct_deepstream
        nct_tensorrt
        nct_opencv
        nct_settings
        )

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_LIB_INSTALL_DIR})

INSTALL(DIRECTORY configuration/
        DESTINATION ${PROJECT_MODEL_LIB_CONFIG_INSTALL_DIR}/fire-smoke)

INSTALL(FILES
        models_enc/standard/fire-smoke-cams-classifier.onnx.enc
        models_enc/standard/fire-smoke-classifier.onnx.enc
        #        models_enc/tunnels/model_soup_0.25_x_epoch_107_0.25_x_epoch_110_0.25_x_epoch_107_0.25_x_epoch_111.onnx.enc
        #        models_enc/wildfire/wildfire_cls.onnx.enc
        DESTINATION ${PROJECT_MODEL_BINARY_INSTALL_DIR}/fire-smoke
        )

if (TEST_TRT_MODELS)
    ADD_SUBDIRECTORY(tests)
    ADD_SUBDIRECTORY(benchmarks)
endif (TEST_TRT_MODELS)
