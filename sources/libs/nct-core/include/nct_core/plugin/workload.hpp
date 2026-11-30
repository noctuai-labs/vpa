#pragma once
#include <memory>

#include "nct_core/batch_buffer.hpp"
#include "nct_core/exceptions.hpp"
#include "nct_core/performance/report.hpp"

#include "nct_core/meta/batch_meta.hpp"

#include <mutex>
#include <optional>

namespace nct::ml {

class AWorkload : public perf::PerformanceObservable {
 public:
  explicit AWorkload(const std::string &name) : name(name) {}

  virtual ~AWorkload() = default;

  std::string name;

  /**
   * A method that enriches the buffer with metadata obtained from concrete workload implementation.
   *
   * This function uses "Template method pattern" - It calls the virtual method which should be overridden by concrete
   * class implementation. This virtual function is called "process_buffer"
   *
   * @param batch_buffer a buffer to process and enrich with metadata
   */
  void enrich_buffer(IBatchBuffer &batch_buffer);

  /**
   * The method to call in order to initialize the plugin workload
   *
   * This function uses "Template method pattern" - It calls the virtual method which should be overridden by concrete
   * class implementation. This virtual function is called "initialize"
   */
  void init();

  /**
   * The method called to notify about the stream addition in the batch.
   * This is the point to update the analytical settings of the workload for newly added stream.
   * @param camera_uuid
   */
  virtual void on_stream_added(StreamID stream_id);

  /**
   * Method called when the stream has been removed from analytics.
   * An workload should forget streams analytical settings.
   * @param camera_uuid
   */
  virtual void on_stream_removed(StreamID stream_id);

  void set_use_tracker(bool use_tracker);

 protected:
  virtual std::optional<ml::meta::BatchMeta> process_buffer(IBatchBuffer &batch_buffer) = 0;
  virtual void initialize() = 0;
  int drop_analytic_interval_ = 0;
  bool use_tracker_ = true;

 private:
  std::mutex settings_mutex;
  std::optional<ml::meta::BatchMeta> last_metadata = std::nullopt;
  int frame_count_ = 0;

  std::set<StreamID> enabled_streams;
};

class WorkloadInitializationError : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};
}