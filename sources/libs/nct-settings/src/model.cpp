#include "nct_settings/analytics/model.hpp"
#include <vector>

namespace nct::settings {

namespace {
constexpr std::string_view MODEL_PATH_FIELD_NAME = "path";
constexpr std::string_view INPUT_TENSOR_NAME_FIELD_NAME = "input_tensor_name";
constexpr std::string_view OPTIMIZATION_PROFILES_FIELD_NAME = "optimization_profiles";
constexpr std::string_view TENSOR_SHAPES_FIELD_NAME = "tensor_shapes";
constexpr std::string_view RESOLUTION_FIELD_NAME = "input_resolution";
constexpr std::string_view MODEL_PRECISION_FIELD_NAME = "precision";
constexpr std::string_view NAME_FIELD_NAME = "name";
constexpr std::string_view VERSION_FIELD_NAME = "version";

constexpr std::string_view OPTIMIZATION_PROFILES_MIN_FIELD_NAME = "min_batch_size";
constexpr std::string_view OPTIMIZATION_PROFILES_OPT_FIELD_NAME = "opt_batch_size";
constexpr std::string_view OPTIMIZATION_PROFILES_MAX_FIELD_NAME = "max_batch_size";
}

Model::Model(const std::string &name, const std::string &model_path, const std::string &version,
             const std::string &input_tensor_name, const Resolution &resolution, const ModelPrecision &precision,
             const TensorShapes &tensor_shapes, const std::vector<OptimizationProfile> &optimization_profiles)
    : name(name),
      path(model_path),
      version(version),
      input_tensor_name(input_tensor_name),
      resolution(resolution),
      precision(precision),
      tensor_shapes(tensor_shapes),
      optimization_profiles(optimization_profiles) {
  if (name.empty()) {
    throw InvalidConfiguration("Name cannot be empty");
  }
  if (model_path.empty()) {
    throw InvalidConfiguration("Model path cannot be empty.");
  }
  if (input_tensor_name.empty()) {
    throw InvalidConfiguration("Input tensor name cannot be empty.");
  }
  if (version.empty()) {
    throw InvalidConfiguration("Version field of model cannot be empty");
  }

  input_shape = this->tensor_shapes[input_tensor_name];
}

int Model::get_max_batch_size() const {
  if (!optimization_profiles.empty()) {
    auto max_element = std::max_element(
        optimization_profiles.begin(), optimization_profiles.end(),
        [](const OptimizationProfile &a, const OptimizationProfile &b) { return a.max_batch_size < b.max_batch_size; });
    return max_element->max_batch_size;
  }
  return input_shape[0];
}

NLOHMANN_JSON_SERIALIZE_ENUM(ModelPrecision, {{ModelPrecision::FP16, "FP16"}, {ModelPrecision::FP32, "FP32"}});

ModelPrecision ModelPrecissionSerializer::from_json(const nlohmann::json &json) const {
  return json.get<ModelPrecision>();
}

nlohmann::json ModelPrecissionSerializer::to_json(const ModelPrecision &object) const { return object; }

TensorShape TensorShapeSerializer::from_json(const nlohmann::json &json) const {
  TensorShape input_shape;
  std::for_each(json.begin(), json.end(), [&input_shape](const auto &val) { input_shape.push_back(val); });
  return input_shape;
}

nlohmann::json TensorShapeSerializer::to_json(const TensorShape &object) const {
  auto json = nlohmann::json::array();
  std::for_each(object.begin(), object.end(), [&json](const auto &dim) { json.push_back(dim); });
  return json;
}

TensorShapes TensorShapesSerializer::from_json(const nlohmann::json &json) const {
  auto shapes = TensorShapes();
  for (const auto &[key, val] : json.items()) {
    shapes[key] = tensor_shape_serializer_.from_json(val);
  }
  return shapes;
}

nlohmann::json TensorShapesSerializer::to_json(const TensorShapes &object) const {
  auto json = nlohmann::json::object();
  for (const auto &[tensor_name, tensor_shape] : object) {
    json[tensor_name] = tensor_shape_serializer_.to_json(tensor_shape);
  }

  return json;
}

OptimizationProfile OptimizationProfileSerializer::from_json(const nlohmann::json &json) const {
  OptimizationProfile optimization_profile;

  optimization_profile.min_batch_size = json[OPTIMIZATION_PROFILES_MIN_FIELD_NAME];
  optimization_profile.opt_batch_size = json[OPTIMIZATION_PROFILES_OPT_FIELD_NAME];
  optimization_profile.max_batch_size = json[OPTIMIZATION_PROFILES_MAX_FIELD_NAME];

  return optimization_profile;
};

nlohmann::json OptimizationProfileSerializer::to_json(const OptimizationProfile &object) const {
  auto json = nlohmann::json::object();

  json[OPTIMIZATION_PROFILES_MIN_FIELD_NAME] = object.min_batch_size;
  json[OPTIMIZATION_PROFILES_OPT_FIELD_NAME] = object.opt_batch_size;
  json[OPTIMIZATION_PROFILES_MAX_FIELD_NAME] = object.max_batch_size;

  return json;
}

nlohmann::json ModelSettingsSerializer::to_json(const Model &item) const {
  auto json = nlohmann::json::object();

  json[NAME_FIELD_NAME] = item.name;
  json[MODEL_PATH_FIELD_NAME] = item.path;
  json[VERSION_FIELD_NAME] = item.version;
  json[INPUT_TENSOR_NAME_FIELD_NAME] = item.input_tensor_name;
  json[TENSOR_SHAPES_FIELD_NAME] = tensor_shapes_serializer_.to_json(item.tensor_shapes);
  json[RESOLUTION_FIELD_NAME] = resolution_serializer_.to_json(item.resolution);
  json[MODEL_PRECISION_FIELD_NAME] = model_precision_serializer_.to_json(item.precision);

  auto optimization_profiles_array = nlohmann::json::array();
  std::for_each(item.optimization_profiles.begin(), item.optimization_profiles.end(),
                [&optimization_profiles_array, this](const OptimizationProfile &profile) {
                  optimization_profiles_array.push_back(optimization_profilie_serializer_.to_json(profile));
                });

  json[OPTIMIZATION_PROFILES_FIELD_NAME] = optimization_profiles_array;

  return json;
}

Model ModelSettingsSerializer::from_json(const nlohmann::json &json_object) const {
  const auto &optimization_profiles_json = json_object.at(OPTIMIZATION_PROFILES_FIELD_NAME);
  std::vector<OptimizationProfile> optimization_profiles;
  std::for_each(optimization_profiles_json.begin(), optimization_profiles_json.end(),
                [&optimization_profiles, this](const auto &profile_json) {
                  optimization_profiles.emplace_back(optimization_profilie_serializer_.from_json(profile_json));
                });

  return Model(json_object.at(NAME_FIELD_NAME), json_object.at(MODEL_PATH_FIELD_NAME),
               json_object.at(VERSION_FIELD_NAME), json_object.at(INPUT_TENSOR_NAME_FIELD_NAME),
               resolution_serializer_.from_json(json_object.at(RESOLUTION_FIELD_NAME)),
               model_precision_serializer_.from_json(json_object.at(MODEL_PRECISION_FIELD_NAME)),
               tensor_shapes_serializer_.from_json(json_object.at(TENSOR_SHAPES_FIELD_NAME)), optimization_profiles);
}

}