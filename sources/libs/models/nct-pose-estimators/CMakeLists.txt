SET(PROJECT_NAME nct_pose_estimators)
PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

NCT_DOWNLOAD_MODEL(
        ${CMAKE_CURRENT_SOURCE_DIR}/models
        TRTPose
        models/trt_pose_export/onnx/joined_gd_coco_cb_generated20000_epoch_95.onnx
        1
        .
)

NCT_ADD_ENCRYPTED_MODEL(${PROJECT_NAME} models/joined_gd_coco_cb_generated20000_epoch_95.onnx models_enc/joined_gd_coco_cb_generated20000_epoch_95.onnx.enc)

ADD_LIBRARY(
        ${PROJECT_NAME}
        SHARED
        include/nct_pose_estimators/trt_pose/postprocessing/assignment_maker.hpp
        include/nct_pose_estimators/trt_pose/postprocessing/score_graph_builder.hpp
        include/nct_pose_estimators/trt_pose/postprocessing/skeletons_filter.hpp
        include/nct_pose_estimators/trt_pose/postprocessing/parts_connector.hpp
        include/nct_pose_estimators/trt_pose/postprocessing/skeletons_extractor.hpp
        include/nct_pose_estimators/trt_pose/postprocessing/topology_builder.hpp

        src/trt_pose/postprocessing/parse/connect_parts.hpp
        src/trt_pose/postprocessing/parse/connect_parts.cpp
        src/trt_pose/postprocessing/parse/find_peaks.hpp
        src/trt_pose/postprocessing/parse/find_peaks.cpp
        src/trt_pose/postprocessing/parse/munkres.hpp
        src/trt_pose/postprocessing/parse/munkres.cpp
        src/trt_pose/postprocessing/parse/paf_score_graph.hpp
        src/trt_pose/postprocessing/parse/paf_score_graph.cpp
        src/trt_pose/postprocessing/parse/refine_peaks.hpp
        src/trt_pose/postprocessing/parse/refine_peaks.cpp
        src/trt_pose/postprocessing/parse/utils/CoverTable.hpp
        src/trt_pose/postprocessing/parse/utils/PairGraph.hpp

        include/nct_pose_estimators/trt_pose/postprocessing/peak_finder.hpp
        src/trt_pose/postprocessing/peak_finder.cpp
        include/nct_pose_estimators/trt_pose/postprocessing/peak_refiner.hpp
        src/trt_pose/postprocessing/peak_refiner.cpp
        include/nct_pose_estimators/trt_pose/postprocessor.hpp
        src/trt_pose/postprocessing/postprocessor.cpp
        include/nct_pose_estimators/trt_pose/postprocessing/tensor_shape_validator.hpp
        src/trt_pose/postprocessing/peak_refiner.cpp
        include/nct_pose_estimators/trt_pose/postprocessing/topology_builder.hpp
        src/trt_pose/postprocessing/topology_builder.cpp
        include/nct_pose_estimators/trt_pose/postprocessing/score_graph_builder.hpp
        src/trt_pose/postprocessing/score_graph_builder.cpp
        include/nct_pose_estimators/trt_pose/postprocessing/assignment_maker.hpp
        src/trt_pose/postprocessing/assignment_maker.cpp
        include/nct_pose_estimators/trt_pose/postprocessing/parts_connector.hpp
        src/trt_pose/logging.hpp src/trt_pose/postprocessing/parts_connector.cpp
        include/nct_pose_estimators/trt_pose/postprocessing/skeletons_extractor.hpp
        src/trt_pose/postprocessing/skeletons_extractor.cpp
        include/nct_pose_estimators/trt_pose/postprocessing/skeletons_filter.hpp
        src/trt_pose/postprocessing/skeletons_filter.cpp
        include/nct_pose_estimators/trt_pose/postprocessing/extracted_skeleton.hpp
        include/nct_pose_estimators/trt_pose/postprocessing/tensor_shape_validator.hpp
        src/trt_pose/postprocessing/tensor_shape_validator.cpp
        include/nct_pose_estimators/trt_pose/postprocessing/postprocesing_params.hpp
        include/nct_pose_estimators/model_factory.hpp
        include/nct_pose_estimators/trt_pose/model_runner.hpp
        src/trt_pose/model_runner.cpp
        src/model_factory.cpp)

TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC include/)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ../../nct-tensorrt/include)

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

INSTALL(FILES models_enc/joined_gd_coco_cb_generated20000_epoch_95.onnx.enc
        DESTINATION ${PROJECT_MODEL_BINARY_INSTALL_DIR}/pose-estimators)

INSTALL(FILES configuration/trt_pose.json
        DESTINATION ${PROJECT_MODEL_LIB_CONFIG_INSTALL_DIR}/pose-estimators)

if (TEST_TRT_MODELS)
    ADD_SUBDIRECTORY(tests)
    ADD_SUBDIRECTORY(benchmarks)
endif (TEST_TRT_MODELS)