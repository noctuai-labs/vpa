SET(PROJECT_NAME nct_detectors)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

NCT_DOWNLOAD_MODEL(
        ${CMAKE_CURRENT_SOURCE_DIR}/models
        YoloXCoco
        models/onnx-vpa/yolox_s_352_608.onnx
        1
        .
)
NCT_ADD_ENCRYPTED_MODEL(${PROJECT_NAME} models/yolox_s_352_608.onnx models_enc/yolox_s_default.onnx.enc)

NCT_DOWNLOAD_MODEL(
        ${CMAKE_CURRENT_SOURCE_DIR}/models
        BedExit
        yolox_bed_exit.onnx
        1
        .
)
NCT_ADD_ENCRYPTED_MODEL(${PROJECT_NAME} models/yolox_bed_exit.onnx models_enc/yolox_bed_exit.onnx.enc)

NCT_DOWNLOAD_MODEL(
        ${CMAKE_CURRENT_SOURCE_DIR}/models
        FallDetector
        yolox_person_detector.onnx
        1
        .
)
NCT_ADD_ENCRYPTED_MODEL(${PROJECT_NAME} models/yolox_person_detector.onnx models_enc/yolox_fall_detection.onnx.enc)

NCT_DOWNLOAD_MODEL(
        ${CMAKE_CURRENT_SOURCE_DIR}/models
        PPE-detector-s
        yolox_ppe_s.onnx
        1
        .
)
NCT_ADD_ENCRYPTED_MODEL(${PROJECT_NAME} models/yolox_ppe_s.onnx models_enc/yolox_ppe.onnx.enc)

#NCT_DOWNLOAD_MODEL(
#        ${CMAKE_CURRENT_SOURCE_DIR}/models
#        FlareDetector
#        models/onnx/yolox_flares.onnx
#        4
#        .
#)
#NCT_ADD_ENCRYPTED_MODEL(${PROJECT_NAME} models/yolox_flares.onnx models_enc/yolox_flares.onnx.enc)

NCT_DOWNLOAD_MODEL(
        ${CMAKE_CURRENT_SOURCE_DIR}/models
        PersonDetector
        models/onnx/best_ckpt.onnx
        1
        .
)
NCT_ADD_ENCRYPTED_MODEL(${PROJECT_NAME} models/best_ckpt.onnx models_enc/yolox_s_intruder_detection.onnx.enc)

if (BUILD_NCBIR)
    NCT_ADD_ENCRYPTED_MODEL(${PROJECT_NAME} models/yolov5s_v61_352_608.onnx models_enc/yolov5s_v61_352_608.onnx.enc)
endif ()

######## Source files def
# list all the *.cpp files for project
ADD_LIBRARY(
        ${PROJECT_NAME}
        SHARED
        include/nct_detectors/model_runner_factory.hpp
        include/nct_detectors/postprocessing/nms_runner.hpp
        include/nct_detectors/postprocessing/label_mapper.hpp
        include/nct_detectors/postprocessing/candidate_parser.hpp
        include/nct_detectors/postprocessing/postprocessors.hpp
        include/nct_detectors/sahi/sahi_calculator.hpp
        include/nct_detectors/sahi/sahi_decorator.hpp
        src/model_runner_factory.cpp
        src/postprocessing/nms_runner.cpp
        src/postprocessing/label_mapper.cpp
        src/postprocessing/candidate_parser.cpp
        src/postprocessing/postprocessors.cpp
        src/sahi/sahi_calculator.cpp
        src/yolo/yolo_based_model_runner.cpp
        src/yolo/yolox_model_runner.cpp
        src/yolo/yolov5_model_runner.cpp
)

TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ../../nct-core/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ../../nct-tensorrt/include)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ../../nct-opencv/include)

NOCTUAI_ADD_CUDA(${PROJECT_NAME})
NOCTUAI_ADD_DEEPSTREAM(${PROJECT_NAME})

TARGET_LINK_LIBRARIES(${PROJECT_NAME} nct_core nct_deepstream nct_tensorrt nct_opencv nct_settings)

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_LIB_INSTALL_DIR}
        COMPONENT libs-detectors)

if (BUILD_NCBIR)
    INSTALL(FILES models_enc/yolov5s_v61_352_608.onnx.enc
            DESTINATION ${PROJECT_MODEL_BINARY_INSTALL_DIR}/detectors)
endif ()

INSTALL(FILES
        models_enc/yolox_bed_exit.onnx.enc
        models_enc/yolox_fall_detection.onnx.enc
        DESTINATION ${PROJECT_MODEL_BINARY_INSTALL_DIR}/detectors/healthcare)

INSTALL(FILES
        models_enc/yolox_s_default.onnx.enc
        models_enc/yolox_ppe.onnx.enc
        #        models_enc/yolox_flares.onnx.enc
        models_enc/yolox_s_intruder_detection.onnx.enc
        DESTINATION ${PROJECT_MODEL_BINARY_INSTALL_DIR}/detectors)

INSTALL(DIRECTORY configuration/
        DESTINATION ${PROJECT_MODEL_LIB_CONFIG_INSTALL_DIR}/detectors)

if (TEST_TRT_MODELS)
    ADD_SUBDIRECTORY(benchmarks)
endif (TEST_TRT_MODELS)

ADD_SUBDIRECTORY(tests)
