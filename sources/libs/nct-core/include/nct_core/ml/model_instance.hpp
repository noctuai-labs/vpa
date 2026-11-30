#pragma once
#include "tensor.hpp"

#include "nct_core/exceptions.hpp"
#include "nct_settings/analytics/model.hpp"

#include <algorithm>
#include <vector>

namespace nct::ml {

/**
 * An interface for a class that handles the buffer order to Model Instance.
 * The implementation of this interface needs to convert Tensors (or whatever it uses)
 * to the array of buffer pointers.
 */
class IModelIOBuffers {
 public:
  virtual ~IModelIOBuffers() = default;
  /**
   * Returns the buffers to tensor data that is matching the DNN input(s) and output(s).
   *
   * @return Vector of GPU buffer pointers.
   */
  [[nodiscard]] virtual std::vector<void *> gpu_buffers() const = 0;
};

using TensorRefVector = std::vector<std::reference_wrapper<ITensor>>;

class DefaultModelIOBuffers : public IModelIOBuffers {
 public:
  explicit DefaultModelIOBuffers(const TensorRefVector &tensors) {
    std::transform(
        tensors.begin(),
        tensors.end(),
        std::back_inserter(gpu_buffers_),
        [](const ITensor &tensor) {
          return tensor.gpu_ptr();
        }
    );
  }

  std::vector<void *> gpu_buffers() const override {
    return gpu_buffers_;
  }
 private:
  std::vector<void *> gpu_buffers_;
};

/**
 * An interface for a Model Instance.
 * Model instance is an actual DNN thing.
 * The implementation of this class should not be aware of what model its running.
 * The only thing that matters here is the
 */
class IModelInstance {
 public:
  IModelInstance(const settings::Model &model_settings) : model_settings(model_settings) {}

  virtual ~IModelInstance() = default;

  virtual void run(IModelIOBuffers &io_buffers, int batch_size) = 0;

  settings::Model model_settings;
};

class ModelLoadingError : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

}