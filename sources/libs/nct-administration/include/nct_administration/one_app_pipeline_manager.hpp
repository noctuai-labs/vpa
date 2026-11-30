#pragma once
#include <nct_core/pipeline/pipeline.hpp>
#include <nct_settings/analytics.hpp>
#include <set>
#include <mutex>

namespace nct::adm {

struct OneApplicationStreamsSelection {
  std::set<UUID> to_add;
  std::set<UUID> to_remove;
  std::set<UUID> to_keep;

  bool operator==(const OneApplicationStreamsSelection& rhs) const {
    return std::tie(to_add, to_remove, to_keep) == std::tie(rhs.to_add, rhs.to_remove, rhs.to_keep);
  }
  bool operator!=(const OneApplicationStreamsSelection& rhs) const { return !(rhs == *this); }
};

class OneApplicationStreamSelector {
 public:
  OneApplicationStreamsSelection select(const std::set<UUID>& requested_streams) const;
  void update_current(const std::set<UUID>& current_streams);

 private:
  std::set<UUID> current_streams_;
};

class OneApplicationStreamGuardian {
 public:
  std::set<UUID> get_streams_with_difference(const std::map<UUID, StreamSettings>& requested_streams) const;
  void update_current(const std::map<UUID, StreamSettings>& current_streams);

 private:
  std::map<UUID, StreamSettings> current_streams_;
};

class OneApplicationPipelineManager {
 public:
  void initialize(std::shared_ptr<IPipeline> pipeline);
  void update(const settings::AnalyzedStreams& analyzed_streams);

 private:
  std::mutex mutex_;
  std::shared_ptr<IPipeline> pipeline_;

  OneApplicationStreamSelector stream_selector_;
  OneApplicationStreamGuardian stream_guardian_;
};

struct CannotChangeExistingStreamConnection : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

struct InvalidAnalyticRequested : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

}