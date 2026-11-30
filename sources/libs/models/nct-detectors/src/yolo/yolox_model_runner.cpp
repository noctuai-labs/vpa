#include "nct_detectors/yolo/yolox_model_runner.hpp"
#include <nct_opencv/frames/transformers/resizer.hpp>

namespace nct::ml::detector {

YoloXModelRunner::YoloXModelRunner(
    std::unique_ptr<IModelInstance> &&model_instance,
    std::unique_ptr<LabelMapper> &&label_mapper
) : YoloBasedModelRunner(
    std::move(model_instance),
    std::move(label_mapper),
    // Implementation specific for this Yolo family
    IOTensorNames{
        "images",
        "boxes",
        "classes",
        "scores"
    },
    std::make_unique<frames::opencv::MaintainAspectRatioBottomRightPadResizer>(),
    std::make_unique<RGBFloat0to255NHWCFramesGPUCompactedBuffer>(
        model_instance->model_settings.get_max_batch_size(),
        model_instance->model_settings.resolution
    ),
    false
) {
}

}
