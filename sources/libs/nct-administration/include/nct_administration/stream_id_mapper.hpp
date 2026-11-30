#pragma once
#include <nct_core/camera_info.hpp>
#include <nct_core/utils/uuid.hpp>
#include <nct_core/exceptions.hpp>
#include <nct_communication/broker.hpp>

#include <string>
#include <memory>
#include <unordered_map>

namespace nct::adm {

class IStreamIDResolver {
 public:
  virtual ~IStreamIDResolver() = default;
  [[nodiscard]] virtual const UUID& get(const StreamID& stream_id) const = 0;
  [[nodiscard]] virtual StreamID get(const UUID& stream_uuid) const = 0;

  virtual void register_stream(const UUID& stream_uuid, StreamID stream_id) = 0;
  virtual void unregister_stream(const UUID& stream_uuid) = 0;
  virtual void unregister_stream(const StreamID& stream_uuid) = 0;
};

class StreamIDResolver : public IStreamIDResolver {
  using LeftIDMap = std::unordered_map<UUID, StreamID>;
  using RightIDMap = std::unordered_map<StreamID, UUID>;

 public:
  StreamIDResolver();
  [[nodiscard]] const UUID& get(const StreamID& stream_id) const override;
  [[nodiscard]] StreamID get(const UUID& stream_uuid) const override;

  void register_stream(const UUID& stream_uuid, StreamID stream_id) override;
  void unregister_stream(const UUID& stream_uuid) override;
  void unregister_stream(const StreamID& stream_uuid) override;

 private:
  void on_source_status_changed(const communication::SourceStatus& status);
  communication::BrokerConnection source_status_connection_;

  LeftIDMap left_id_map_;
  RightIDMap right_id_map_;
};

class StreamNotFoundError : public NoctuaiError {
 public:
  explicit StreamNotFoundError(const UUID& uuid);
  explicit StreamNotFoundError(StreamID id);
};

class StreamAlreadyRegisteredError : public NoctuaiError {
 public:
  explicit StreamAlreadyRegisteredError(const UUID& uuid);
  explicit StreamAlreadyRegisteredError(const StreamID& id);
};
}