#pragma once
#include "settings_manager.hpp"
#include <nct_core/exceptions.hpp>
#include <nct_core/pipeline/pipeline.hpp>
#include <nct_core/stream.hpp>
#include <nct_core/task.hpp>
#include <nct_communication/broker.hpp>

#include <queue>
#include <memory>
#include <mutex>
#include <unordered_set>

#include "exceptions.hpp"

namespace nct::adm {

class PipelineManager {
 public:
  void initialize(std::shared_ptr<IPipeline> pipeline);

  void enable_analytics(const UUID &stream_uuid, const StreamSettings &stream,
                        const settings::StreamAnalytics &settings);
  void update_analytics(const UUID &stream_uuid, const settings::StreamAnalytics &settings);
  void disable_analytics(const UUID &stream_uuid, const Analytics &tasks);

  void snapshot(const std::string &name);
  [[nodiscard]] const std::vector<UUID> get_running_streams() const;
  void reset_stream(const UUID &stream_id);

 private:
  std::recursive_mutex mutex_;
  std::shared_ptr<IPipeline> pipeline_;

  bool validate_offline_mode(const StreamSettings &stream);
  void update_analytics_unchecked(const UUID &stream_uuid, const settings::StreamAnalytics &settings);
  void disable_stream_unchecked(const UUID &stream_uuid);
  void check_initialized() const;
};

class PipelineManagerNotInitialized : public NoctuaiError {
 public:
  PipelineManagerNotInitialized();
};

}