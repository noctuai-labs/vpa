#include <nct_core/packing.hpp>
#include <nct_core/utils/filesystem.hpp>
#include <nct_detectors/model_runner_factory.hpp>
#include <nct_detectors/sahi/sahi_decorator.hpp>
#include <nct_detectors/yolo/yolov5_model_runner.hpp>
#include <nct_detectors/yolo/yolox_model_runner.hpp>
#include <nct_tensorrt/dynamic_batch_model_instance.hpp>

#include <fmt/format.h>
#include <boost/algorithm/string.hpp>

namespace nct::ml {

namespace {
constexpr std::string_view LOG_TAG = "DetectorFactory";
}

bool is_sahi_enabled(const std::string &env_var) { return boost::algorithm::to_lower_copy(env_var) == "true"; }

struct ModelInfo {
  std::string settings_path;
  LabelMapperVariant mapper_variant;
  DetectorRunnerBackend runner_backend;
};

const std::map<std::string, ModelInfo> CONFIGURATIONS = {
    {"YoloV5S", ModelInfo{PackingHelper::get_model_conf_abs_path("detectors/yolov5s.json"), LabelMapperVariant::COCO80,
                          DetectorRunnerBackend::YOLOV5}},
    {"OriginalYoloxS", ModelInfo{PackingHelper::get_model_conf_abs_path("detectors/yolox_s_original.json"),
                                 LabelMapperVariant::COCO80, DetectorRunnerBackend::YOLOX}},
    {"BedExit", ModelInfo{PackingHelper::get_model_conf_abs_path("detectors/yolox_bed_exit.json"),
                          LabelMapperVariant::BedExit5, DetectorRunnerBackend::YOLOX}},
    {"FallDetection", ModelInfo{PackingHelper::get_model_conf_abs_path("detectors/yolox_fall_detection.json"),
                                LabelMapperVariant::COCO80, DetectorRunnerBackend::YOLOX}},
    {"PPE", ModelInfo{PackingHelper::get_model_conf_abs_path("detectors/yolox_ppe.json"), LabelMapperVariant::COCO80,
                      DetectorRunnerBackend::YOLOX}},
    {"FlareInspection", ModelInfo{PackingHelper::get_model_conf_abs_path("detectors/yolox_flares.json"),
                                  LabelMapperVariant::FlareInspection, DetectorRunnerBackend::YOLOX}},
    {"IntruderDetection", ModelInfo{PackingHelper::get_model_conf_abs_path("detectors/yolox_s_intruder_detection.json"),
                                    LabelMapperVariant::COCO80, DetectorRunnerBackend::YOLOX}},
    {"IntruderDetectionSAHI",
     ModelInfo{PackingHelper::get_model_conf_abs_path("detectors/yolox_s_intruder_detection_sahi.json"),
               LabelMapperVariant::COCO80, DetectorRunnerBackend::SAHI}}};

settings::Model read_model_settings(const std::string &path) {
  using namespace settings;
  ModelSettingsSerializer serializer;

  const auto json_string = Filesystem::read_string(path);
  const auto model_config = serializer.from_json_string(json_string);

  if (!model_config.has_value()) {
    Log::error(LOG_TAG, fmt::format("Could not read model settings from path, {}, got: [{}]", path, json_string));
    throw NoctuaiError("Detector model settings parsing error");
  }

  return *model_config;
}

std::optional<ModelInfo> get_model_info(const std::string &detector_version) {
  if (!CONFIGURATIONS.contains(detector_version)) {
    return std::nullopt;
  }

  return CONFIGURATIONS.at(detector_version);
}

std::unique_ptr<ADetectorModelRunner> DetectorModelRunnerFactory::create(CUDAParameters &cuda_parameters,
                                                                         const std::string &detector_version) {
  const auto &model_info = get_model_info(detector_version);

  if (!model_info) {
    Log::error(LOG_TAG, fmt::format("Could not find configuration for detector: {}", detector_version));
    return nullptr;
  }

  const auto model_settings = read_model_settings(model_info->settings_path);

  auto model_instance = create_trt_model_instance(cuda_parameters, model_settings);
  auto label_mapper = LabelMapper::create(model_info->mapper_variant);

  if (model_info->runner_backend == DetectorRunnerBackend::YOLOX) {
    return std::make_unique<detector::YoloXModelRunner>(std::move(model_instance), std::move(label_mapper));
  } else if (model_info->runner_backend == DetectorRunnerBackend::YOLOV5) {
    return std::make_unique<detector::YoloV5ModelRunner>(std::move(model_instance), std::move(label_mapper));
  } else if (model_info->runner_backend == DetectorRunnerBackend::SAHI) {
    const bool sahi_enabled{is_sahi_enabled(INTRUDER_DETECTION_SAHI_ENABLED)};
    return std::make_unique<detector::SAHIDecorator<detector::YoloXModelRunner>>(
        sahi_enabled, std::move(model_instance), std::move(label_mapper));
  }

  Log::error(LOG_TAG, "Selected unsupported model runner backend");
  return nullptr;
}

std::unique_ptr<IModelInstance> DetectorModelRunnerFactory::create_model_instance(CUDAParameters &cuda_parameters,
                                                                                  const std::string &detector_version) {
  const auto &model_info = get_model_info(detector_version);

  if (!model_info) {
    Log::error(LOG_TAG, fmt::format("Could not find configuration for detector: {}", detector_version));
    return nullptr;
  }

  const auto model_settings = read_model_settings(model_info->settings_path);

  return create_trt_model_instance(cuda_parameters, model_settings);
}

}