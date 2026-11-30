#pragma once

#include "nct_detectors/yolo/yolo_based_model_runner.hpp"

namespace nct::ml::detector {

class YoloV5ModelRunner : public YoloBasedModelRunner {

 public:
  explicit YoloV5ModelRunner(
      std::unique_ptr<IModelInstance> &&model_instance,
      std::unique_ptr<LabelMapper> &&label_mapper
  );

};

}