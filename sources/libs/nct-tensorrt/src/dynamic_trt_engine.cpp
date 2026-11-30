#include "nct_tensorrt/dynamic_trt_engine.hpp"

#include "logger.h"
#include "cache_resolver.hpp"
#include <nct_core/utils/filesystem.hpp>
#include <nct_core/log.hpp>
#include <nct_settings/analytics/model.hpp>
#include <nct_sec/app_io.hpp>

#include <NvInferPlugin.h>
#include <NvOnnxParser.h>

#include <fmt/format.h>
#include <magic_enum.hpp>

namespace nct::ml::tensorrt {

constexpr std::string_view LOG_TAG = "TRTEngine";
constexpr std::string_view SECRET_LOCATION = "/opt/noctuai/secret";

std::string get_matching_settings_path(const std::string &engine_path) {
  return fmt::format("{}_settings.json", engine_path);
}

Blob get_model_secret() { return Filesystem::read_binary(std::string(SECRET_LOCATION)); }

std::ostream &operator<<(std::ostream &os, const nvinfer1::Dims &tensor_dims) {
  os << "{";
  int i = 0;
  for (; i < tensor_dims.nbDims - 1; i++) {
    os << tensor_dims.d[i] << ", ";
  }
  os << tensor_dims.d[i] << "}";
  return os;
}

DynamicTRTEngine::DynamicTRTEngine(const settings::Model &model_settings, const CUDAParameters &cuda_parameters,
                                   int profile_idx)
    : settings_(model_settings),
      cuda_parameters_(cuda_parameters),
      profile_idx_(profile_idx),
      optimization_configurator_(model_settings) {
  cached_engine_path_ = fmt::format(
      "{}_profile_{}", CacheResolver::get_cached_engine_path(std::string(ENGINE_CACHE_DIR), model_settings.path),
      profile_idx);
  cached_settings_path_ = get_matching_settings_path(cached_engine_path_);

  auto plugins_init_status = initLibNvInferPlugins(&gLogger, "");
  runtime_ = std::unique_ptr<nvinfer1::IRuntime>(nvinfer1::createInferRuntime(gLogger.getTRTLogger()));

  Log::debug(LOG_TAG, fmt::format("Plugin initialization status: {}", plugins_init_status));
  if (!plugins_init_status) {
    throw TRTInitializationError("Could not initialize TensorRT plugins");
  }

  auto create_from_onnx = [this]() {
    Log::debug(LOG_TAG, "Creating TRT engine from configured ONNX file");
    build_from_onnx();
    save_engine();
  };

  if (Filesystem::exists(cached_engine_path_) && is_cached_engine_compatible()) {
    try {
      load_engine();
    } catch (const ModelLoadingError &err) {
      Log::error(LOG_TAG, fmt::format("Cannot load cached tensorrt entry, reason: {}. Rebuilding cache.", err.what()));
      create_from_onnx();
    }
  } else {
    create_from_onnx();
  }

  context_ = std::unique_ptr<nvinfer1::IExecutionContext>(engine_->createExecutionContext());
  log_io_tensor_summary();
}

void DynamicTRTEngine::run(IModelIOBuffers &io_buffers, int batch_size) {
  Log::debug(LOG_TAG, fmt::format("Running the {} model with dynamic batch size: {}", settings_.name, batch_size));

  auto buffers_in_order = io_buffers.gpu_buffers();

  set_input_dimensions(batch_size);

  for (auto i = 0; i < engine_->getNbIOTensors(); i++) {
    auto tensor_name = engine_->getIOTensorName(i);
    context_->setTensorAddress(tensor_name, buffers_in_order[i]);
  }

  context_->enqueueV3(cuda_parameters_.cuda_stream);
  cudaStreamSynchronize(cuda_parameters_.cuda_stream);
}

bool DynamicTRTEngine::is_cached_engine_compatible() {
  try {
    const auto serializer = settings::ModelSettingsSerializer();
    const auto json_string = Filesystem::read_string(cached_settings_path_);

    const auto settings = serializer.from_json_string(json_string);
    return settings == settings_;
  } catch (const FileNotExist &err) {
    Log::error(LOG_TAG, fmt::format("Cached engine settings dump does not exist: {}. Cached engine is not compatible",
                                    err.what()));
    return false;
  } catch (const NoctuaiError &err) {
    Log::error(LOG_TAG, fmt::format("Could not read serialized settings for model instance, reason: {}", err.what()));
    return false;
  }
}

void DynamicTRTEngine::load_engine() {
  Log::info(LOG_TAG, fmt::format("Loading trt engine {}", cached_engine_path_));

  try {
    auto encrypted_engine = Filesystem::read_binary(cached_engine_path_);
    auto decrypted_blob = sec::AppIO::decrypt(get_model_secret(), encrypted_engine);
    engine_ = std::unique_ptr<nvinfer1::ICudaEngine>(
        runtime_->deserializeCudaEngine(decrypted_blob.data(), decrypted_blob.size()));
    if (!engine_) {
      throw ModelLoadingError("Cannot deserialize engine [" + cached_engine_path_ + "]");
    }
  } catch (const FileNotExist &) {
    const auto msg =
        fmt::format("Serialized engine file [" + cached_engine_path_ + "] does not exist");  // TODO: Not necessary true
    Log::error(LOG_TAG, msg);
    throw ModelLoadingError(msg);
  }
}

void DynamicTRTEngine::save_engine() {
  if (Filesystem::exists(cached_engine_path_)) {
    Log::warn(LOG_TAG, fmt::format("Engine at: [{}] already exists, it will be overwritten", cached_engine_path_));
  }
  try {
    auto engine_blob = Blob(static_cast<uint8_t *>(serialized_engine_->data()),
                            static_cast<uint8_t *>(serialized_engine_->data()) + serialized_engine_->size());
    auto encrypted_blob = sec::AppIO::encrypt(get_model_secret(), engine_blob);
    Filesystem::save_binary(encrypted_blob, cached_engine_path_);

    auto serialized_settings = settings::ModelSettingsSerializer().to_json_string(settings_);
    Filesystem::save_data(static_cast<char *>(serialized_settings.data()), serialized_settings.size(),
                          cached_settings_path_);
  } catch (const CannotOpenFile &error) {
    Log::warn(LOG_TAG, fmt::format("Engine cannot be cached, reason: {}", error.what()));
  }
}

void DynamicTRTEngine::log_io_tensor_summary() const {
  auto io_tensors_count = engine_->getNbIOTensors();

  std::stringstream ss;
  ss << "IO tensors for model: [" << settings_.name << "]:";
  for (auto i = 0; i < io_tensors_count; i++) {
    auto tensor_name = engine_->getIOTensorName(i);
    ss << "\n\t" << i << ". " << engine_->getIOTensorName(i) << "\tdim: " << engine_->getTensorShape(tensor_name)
       << "\tmode: " << magic_enum::enum_name(engine_->getTensorIOMode(tensor_name))
       << "\tdtype: " << magic_enum::enum_name(engine_->getTensorDataType(tensor_name));
  }

  Log::info(LOG_TAG, ss.str());
}

void DynamicTRTEngine::build_from_onnx() {
  using settings::ModelPrecision;
  using namespace nvinfer1;

  Log::info(LOG_TAG,
            fmt::format("Building the model with dynamic batch size from ONNX [{}]", settings_.name, settings_.path));

  if (!Filesystem::exists(settings_.path)) {
    throw ModelLoadingError(fmt::format("ONNX model path [{}] does not exist", settings_.path));
  }

  auto builder_ptr = std::unique_ptr<IBuilder>(createInferBuilder(gLogger.getTRTLogger()));
  auto network_definition_flags = 1 << static_cast<uint32_t>(NetworkDefinitionCreationFlag::kEXPLICIT_BATCH);
  auto network_definition = std::unique_ptr<INetworkDefinition>(builder_ptr->createNetworkV2(network_definition_flags));
  auto parser = std::unique_ptr<nvonnxparser::IParser>(nvonnxparser::createParser(*network_definition, gLogger));

  auto encrypted_model = Filesystem::read_binary(settings_.path);
  auto decrypted_model = sec::AppIO::decrypt(get_model_secret(), encrypted_model);

  auto parsing_status = parser->parse(decrypted_model.data(), decrypted_model.size());

  if (!parsing_status) {
    throw ModelLoadingError(fmt::format("Failed to parse network from file: {}", settings_.path));
  }

  auto config = std::unique_ptr<IBuilderConfig>(builder_ptr->createBuilderConfig());

  if (settings_.precision == ModelPrecision::FP16) {
    config->setFlag(BuilderFlag::kFP16);
  }

  auto profiles = optimization_configurator_.get(*builder_ptr);
  config->addOptimizationProfile(profiles[profile_idx_]);

  serialized_engine_ = std::unique_ptr<IHostMemory>(builder_ptr->buildSerializedNetwork(*network_definition, *config));

  engine_ = std::unique_ptr<ICudaEngine>(
      runtime_->deserializeCudaEngine(serialized_engine_->data(), serialized_engine_->size()));

  if (!engine_) {
    throw ModelLoadingError(fmt::format("Failed to build the network from file: {}", settings_.path));
  }
}

void DynamicTRTEngine::set_input_dimensions(int batch_size) {
  auto input_dimensions = optimization_configurator_.get_input_dimensions(batch_size);
  const auto input_no = input_dimensions.size();

  for (auto i = 0; i < input_no; i++) {
    auto binding_idx = i;
    auto tensor_name = engine_->getIOTensorName(binding_idx);
    Log::debug(LOG_TAG,
               fmt::format("Model: {}, binding idx: {}, binding_name: {}", settings_.name, binding_idx, tensor_name));
    context_->setInputShape(tensor_name, input_dimensions[i]);
  }
}
}
