#pragma once

#include <nct_settings/settings.hpp>
#include <nct_core/geometry/primitives.hpp>
#include <vector>
#include <nct_core/serialization.hpp>

namespace nct::settings {

enum class ModelPrecision { FP16, FP32 };

struct OptimizationProfile {
  int min_batch_size;
  int opt_batch_size;
  int max_batch_size;

  bool operator==(const OptimizationProfile &rhs) const {
    return std::tie(min_batch_size, opt_batch_size, max_batch_size) ==
           std::tie(rhs.min_batch_size, rhs.opt_batch_size, rhs.max_batch_size);
  }
  bool operator!=(const OptimizationProfile &rhs) const { return !(*this == rhs); }
};

using TensorShape = std::vector<int>;
using TensorShapes = std::map<std::string, TensorShape>;

/**
 * Settings for the model instance
 *
 * Model path, input tensor name are self-explanatory.
 *
 * Input shape:
 * This is the shape of the inputs: -1 means that this dimension is dynamic and will be replaced with
 * correct batch size during model execution.
 */
class Model {
 public:
  explicit Model(const std::string &name, const std::string &model_path, const std::string &version,
                 const std::string &input_tensor_name, const Resolution &resolution, const ModelPrecision &precision,
                 const TensorShapes &tensor_shapes, const std::vector<OptimizationProfile> &optimization_profiles = {});

  std::string name;
  std::string path;
  std::string version;
  std::string input_tensor_name;
  ModelPrecision precision;
  Resolution resolution;
  TensorShape input_shape;
  TensorShapes tensor_shapes;
  std::vector<OptimizationProfile> optimization_profiles;

  bool operator==(const Model &rhs) const {
    return std::tie(name, path, version, input_tensor_name, precision, resolution, input_shape, tensor_shapes,
                    optimization_profiles) == std::tie(rhs.name, rhs.path, rhs.version, rhs.input_tensor_name,
                                                       rhs.precision, rhs.resolution, rhs.input_shape,
                                                       rhs.tensor_shapes, rhs.optimization_profiles);
  }
  bool operator!=(const Model &rhs) const { return !(*this == rhs); }

  [[nodiscard]] int get_max_batch_size() const;
};

class ModelPrecissionSerializer : public Serializer<ModelPrecision> {
 public:
  ModelPrecision from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const ModelPrecision &object) const override;
};

class TensorShapeSerializer : public Serializer<TensorShape> {
 public:
  TensorShape from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const TensorShape &object) const override;
};

class TensorShapesSerializer : public Serializer<TensorShapes> {
 public:
  TensorShapes from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const TensorShapes &object) const override;

 private:
  TensorShapeSerializer tensor_shape_serializer_;
};

class OptimizationProfileSerializer : public Serializer<OptimizationProfile> {
 public:
  OptimizationProfile from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const OptimizationProfile &object) const override;

 private:
  TensorShapeSerializer tensor_shape_serializer_;
};

class ModelSettingsSerializer : public Serializer<Model> {
 public:
  Model from_json(const nlohmann::json &json) const override;
  nlohmann::json to_json(const Model &object) const override;

 private:
  TensorShapesSerializer tensor_shapes_serializer_;
  ModelPrecissionSerializer model_precision_serializer_;
  OptimizationProfileSerializer optimization_profilie_serializer_;
  ResolutionSerializer resolution_serializer_;
};

}