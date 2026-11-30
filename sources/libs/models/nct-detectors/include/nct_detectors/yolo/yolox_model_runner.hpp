#pragma once
#include <nct_detectors/yolo/yolo_based_model_runner.hpp>

namespace nct::ml::detector {

class YoloXModelRunner : public YoloBasedModelRunner {

 public:
  explicit YoloXModelRunner(
      std::unique_ptr<IModelInstance> &&model_instance,
      std::unique_ptr<LabelMapper> &&label_mapper
  );

};

}