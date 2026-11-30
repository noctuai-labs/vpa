SET(PROJECT_NAME nct_core)
PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX CUDA)


######## Source files def
# list all the *.cpp files for project
ADD_LIBRARY(
        ${PROJECT_NAME}
        SHARED
        include/nct_core/exceptions.hpp
        include/nct_core/batch_buffer.hpp
        include/nct_core/time.hpp
        include/nct_core/plugin/workload.hpp
        include/nct_core/plugin/workload_runner.hpp
        include/nct_core/plugin/buffer_processing_policy.hpp
        include/nct_core/utils/periodic_task.hpp
        include/nct_core/geometry/inference_area_calculator.hpp
        include/nct_core/geometry/primitives.hpp
        include/nct_core/geometry/region_transform.hpp
        include/nct_core/gpu/buffer.hpp
        include/nct_core/gpu/cuda_buffer.hpp
        include/nct_core/common.hpp

        include/nct_core/ml/model_runner.hpp
        include/nct_core/ml/tensor.hpp
        include/nct_core/ml/tasks/detector.hpp

        src/batch_buffer.cpp
        src/plugin/buffer_processing_policy.cpp
        src/plugin/workload.cpp
        src/gpu/cuda_buffer.cpp
        src/time.cpp

        include/nct_core/utils/gpu_parameters.hpp
        include/nct_core/utils/filesystem.hpp
        src/utils/gpu_parameters.cpp
        src/utils/filesystem.cpp
        src/utils/periodic_task.cpp
        include/nct_core/frames/frame_buffer_description.hpp
        include/nct_core/frames/frames_gpu_buffer.hpp
        src/frames/frames_gpu_buffer.cpp
        include/nct_core/plugin/property.hpp
        src/plugin/property.cpp
        include/nct_core/plugin/plugin_settings.hpp
        include/nct_core/ml/tasks/firesmoke.hpp
        include/nct_core/ml/smoothing/score_filter.hpp
        include/nct_core/camera_info.hpp
        include/nct_core/batch.hpp
        include/nct_core/utils/map.hpp
        include/nct_core/ml/score_interpreter.hpp
        include/nct_core/log.hpp
        src/log.cpp
        include/nct_core/frames/frames.hpp
        include/nct_core/frames/transformers/extractor.hpp
        include/nct_core/frames/transformers/resizer.hpp
        include/nct_core/tests/assets.hpp
        include/nct_core/ml/tasks/ppe.hpp
        include/nct_core/ml/tasks/fall_detection.hpp
        include/nct_core/ml/chunked_batch_runner.hpp
        include/nct_core/ml/model_instance.hpp
        src/geometry/inference_area_calculator.cpp
        src/geometry/primitives.cpp
        src/geometry/region_transform.cpp
        include/nct_core/frames/transformers/mosaicer.hpp
        include/nct_core/ml/tasks/appearance_anomaly.hpp
        include/nct_core/ml/tasks/motion_anomaly.hpp
        include/nct_core/ml/tasks/motion_anomaly.hpp
        include/nct_core/frames/transformers/color_transformer.hpp
        include/nct_core/ml/tasks/pose_estimation.hpp
        src/frames/transformers/coord_transformers.cpp
        src/frames/transformers/resizer.cpp
        src/frames/transformers/mosaicer.cpp
        include/nct_core/ml/tasks/action_recognition.hpp
        include/nct_core/pipeline/pipeline.hpp
        include/nct_core/pipeline/result_probe.hpp
        include/nct_core/plugin/buffer_factory.hpp
        include/nct_core/serialization.hpp
        include/nct_core/app_info.hpp
        include/nct_core/communication/broker_connector.hpp
        include/nct_core/utils/uuid.hpp src/utils/uuid.cpp
        src/plugin/logging.hpp
        include/nct_core/utils/env.hpp
        src/utils/env.cpp
        include/nct_core/performance/report.hpp
        src/performance/report.cpp
        include/nct_core/utils/object_pool.hpp
        include/nct_core/meta/frame_meta.hpp
        include/nct_core/meta/batch_meta.hpp
        src/meta/logging.hpp
        src/meta/batch_meta.cpp
        include/nct_core/meta/meta_accessor.hpp
        include/nct_core/ml/common/object_label.hpp
        include/nct_core/ml/tensor_creator.hpp
        include/nct_core/tests/json_helper.hpp
        src/default_logger.hpp
        src/default_logger.cpp
        src/binary.cpp
        src/task.cpp
        include/nct_core/exceptions/pipeline.hpp
        include/nct_core/packing.hpp
        src/packing.cpp
        src/ml/common/object_label.cpp
        include/nct_core/ml/tasks/flareinspection.hpp
        include/nct_core/ml/tasks/intruderdetection.hpp
        include/nct_core/stream.hpp
        src/stream.cpp
        include/nct_core/ml/telemetry.hpp
        include/nct_core/ml/telemetry/telemetry_item.hpp
        src/ml/telemetry.cpp
        include/nct_core/ml/tasks/bed_exit.hpp
        include/nct_core/ml/tasks/detector/settings.hpp
        include/nct_core/ml/tasks/detector/temeletry.hpp
        include/nct_core/ml/tasks/bed_exit/telemetry.hpp
        include/nct_core/ml/tasks/bed_exit/settings.hpp
        include/nct_core/ml/tasks/ppe/model_runner.hpp
        include/nct_core/ml/tasks/ppe/telemetry.hpp
        include/nct_core/ml/tasks/ppe/settings.hpp
        include/nct_core/ml/tasks/flare_inspection/settings.hpp
        include/nct_core/ml/tasks/flare_inspection/telemetry.hpp
        include/nct_core/ml/tasks/intruder_detection/settings.hpp
        include/nct_core/ml/tasks/intruder_detection/telemetry.hpp
        include/nct_core/ml/tasks/motion_anomaly/settings.hpp
        include/nct_core/ml/tasks/pose_estimation/model_runner.hpp
        include/nct_core/ml/tasks/pose_estimation/settings.hpp
        include/nct_core/ml/tasks/fire_smoke/model_runner.hpp
        include/nct_core/ml/tasks/fire_smoke/settings.hpp
        include/nct_core/ml/tasks/fire_smoke/telemetry.hpp
        src/ml/tasks/ppe/settings.cpp
        src/ml/tasks/ppe/telemetry.cpp
        src/ml/tasks/bed_exit/settings.cpp
        src/ml/tasks/bed_exit/telemetry.cpp
        src/ml/tasks/detector/settings.cpp
        src/ml/tasks/detector/telemetry.cpp
        include/nct_core/ml/common/detected_object.hpp
        src/ml/common/detected_object.cpp
        src/ml/tasks/fire_smoke/settings.cpp
        src/ml/tasks/fire_smoke/telemetry.cpp
        src/ml/tasks/fall_detection/settings.cpp
        src/ml/tasks/fall_detection/telemetry.cpp
        include/nct_core/ml/tasks/fall_detection/settings.hpp
        include/nct_core/ml/tasks/fall_detection/telemetry.hpp
        include/nct_core/ml/tasks/fall_detection/model_runner.hpp
        include/nct_core/ml/common/detection_status.hpp
        src/ml/common/detection_status.cpp
        src/ml/tasks/flare_inspection/settings.cpp
        src/ml/tasks/flare_inspection/telemetry.cpp
        src/ml/tasks/intruder_detection/settings.cpp
        src/ml/tasks/intruder_detection/telemetry.cpp
        include/nct_core/ml/tasks/appearance_anomaly/model_runner.hpp
        include/nct_core/ml/tasks/appearance_anomaly/settings.hpp
        include/nct_core/ml/tasks/appearance_anomaly/telemetry.hpp
        src/ml/tasks/appearance_anomaly/settings.cpp
        src/ml/tasks/appearance_anomaly/telemetry.cpp
        src/ml/tasks/motion_anomaly/settings.cpp
        src/ml/tasks/motion_anomaly/telemetry.cpp
        include/nct_core/ml/tasks/motion_anomaly/telemetry.hpp
        include/nct_core/ml/tasks/motion_anomaly/model_runner.hpp
        include/nct_core/ml/tasks/pose_estimation/telemetry.hpp
        src/ml/tasks/pose_estimation/settings.cpp
        src/ml/tasks/pose_estimation/telemetry.cpp
        include/nct_core/ml/tasks/action_recognition/settings.hpp
        include/nct_core/ml/tasks/action_recognition/model_runner.hpp
        include/nct_core/ml/tasks/action_recognition/telemetry.hpp
        src/ml/tasks/action_recognition/settings.cpp
        src/ml/tasks/action_recognition/telemetry.cpp
        src/ml/tasks/action_recognition/model_runner.cpp
        include/nct_core/ml/tasks/wildfire/telemetry.hpp
        include/nct_core/ml/tasks/wildfire.hpp
        src/ml/tasks/wildfire/telemetry.cpp
)

TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC include/)

# CUDA kernels
ADD_LIBRARY(
        noctuai_core_cuda_kernels
        SHARED
        src/frames/buffer_transform_kernels.cu
        src/frames/buffer_transform_kernels.cuh
)

set_target_properties(
        noctuai_core_cuda_kernels
        PROPERTIES
        CUDA_SEPARABLE_COMPILATION ON
)

INSTALL(TARGETS noctuai_core_cuda_kernels LIBRARY DESTINATION ${PROJECT_LIB_INSTALL_DIR} COMPONENT libs-core)

NOCTUAI_ADD_LIBTORCH(${PROJECT_NAME})
NOCTUAI_ADD_GSTREAMER(${PROJECT_NAME})
NOCTUAI_ADD_LIBFMT(${PROJECT_NAME})
NOCTUAI_ADD_CUDA(${PROJECT_NAME})
NOCTUAI_ADD_BOOST(${PROJECT_NAME} boost_filesystem)
NOCTUAI_ADD_OPENSSL(${PROJECT_NAME})
TARGET_LINK_LIBRARIES(${PROJECT_NAME} noctuai_core_cuda_kernels stdc++fs curl Clipper2 date-tz)

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_LIB_INSTALL_DIR}
        COMPONENT libs-core)

cpack_add_component(libs-core
        DISPLAY_NAME "Noctuai core package"
        GROUP libs-core)

ADD_SUBDIRECTORY(tests)