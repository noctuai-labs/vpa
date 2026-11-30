#pragma once

#include "nct_core/meta/meta_accessor.hpp"
#include "nct_administration/context.hpp"

#include "gstnvdsmeta.h"
#include "nvdsmeta.h"

namespace nct::ml::meta {

class DeepstreamMetaAccessor : public IMetaAccessor {
 public:
  explicit DeepstreamMetaAccessor(const adm::IStreamIDResolver &stream_id_resolver, NvDsBatchMeta *nvds_batch_meta);

  BatchMeta read() const override;
  void update(const BatchMeta &to_merge) override;
  void set_creation_timestamp();

 private:
  const adm::IStreamIDResolver &stream_id_resolver_;
  NvDsBatchMeta *nvds_batch_meta_;

  Resolution read_frame_original_resolution(const NvDsFrameMeta &nvds_frame_meta) const;
  Resolution read_frame_processing_resolution(const NvDsFrameMeta &nvds_frame_meta) const;
  std::optional<int> read_frame_number(NvDsFrameMeta *nvds_frame_meta) const;

  std::vector<DetectedObject> read_detected_objects(const NvDsFrameMeta &nv_ds_frame_meta) const;
  TelemetryAnalytics read_frame_telemetry(const NvDsFrameMeta &nv_ds_frame_meta) const;
  void override_detections(const std::vector<DetectedObject> &detections, NvDsFrameMeta &nv_ds_frame_meta);
  void clear_existing_nvds_detections(NvDsFrameMeta &nv_ds_frame_meta);

  void update(const FrameMeta &frame_meta, NvDsFrameMeta &nvds_frame_meta);
  void update(const TelemetryAnalytics &telemetry_analytics, NvDsFrameMeta &nvds_frame_meta);

  static NvDsUserMeta *get_nct_user_meta(NvDsUserMetaList *nvds_user_meta_list, NvDsMetaType meta_type);
};

class InvalidBufferError : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

}