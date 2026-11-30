#include "nct_detectors/yolo/yolov5_model_runner.hpp"
#include "nct_opencv/frames/transformers/resizer.hpp"

namespace nct::ml::detector {

YoloV5ModelRunner::YoloV5ModelRunner(
    std::unique_ptr<IModelInstance> &&model_instance,
    std::unique_ptr<LabelMapper> &&label_mapper
) : YoloBasedModelRunner(
    std::move(model_instance),
    std::move(label_mapper),
    // Implementation specific for this Yolo family
    IOTensorNames{
        "input_1",
        "output_1",
        "output_3",
        "output_2"
    },
    std::make_unique<frames::opencv::MaintainAspectRatioResizer>(),
    std::make_unique<RGBFloat0to1NCHWFramesGPUCompactedBuffer>(
        model_instance->model_settings.get_max_batch_size(),
        model_instance->model_settings.resolution
    ),
    true
) {
}
}
