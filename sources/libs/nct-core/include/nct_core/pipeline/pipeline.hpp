#pragma once
#include "result_probe.hpp"
#include "nct_core/exceptions.hpp"
#include "nct_core/batch_buffer.hpp"

#include <nct_core/stream.hpp>
#include <nct_settings/processing.hpp>
#include <nct_settings/sinks.hpp>
#include <nct_settings/analytics.hpp>

#include <memory>
#include <functional>

namespace nct {

struct PipelineSettings {
  settings::Processing processing;
  settings::SinkSettings sink;
};

struct StreamEntity {
  UUID uuid;
  StreamSettings settings;

  bool operator==(const StreamEntity &rhs) const { return uuid == rhs.uuid && settings == rhs.settings; }

  bool operator!=(const StreamEntity &rhs) const { return !(rhs == *this); }
};

using ResultProbe = std::function<void(const IBatchBuffer &batched_buffer)>;

class IPipeline {
 public:
  virtual ~IPipeline() = default;

  virtual void start() = 0;
  virtual void stop() = 0;

  virtual void add_source_stream(const StreamEntity &stream_entity) = 0;
  virtual void remove_source_stream(const UUID &stream_uuid) = 0;
  virtual void update_analytics_settings(const settings::AnalyticModules &modules) = 0;

  virtual bool has_stream(const UUID &stream_uuid) const = 0;

  virtual void add_result_probe(const ResultProbe &probe) = 0;
  virtual void snapshot(const std::string &name) const = 0;

  virtual void reset_stream(const UUID &stream_id) = 0;
};

}