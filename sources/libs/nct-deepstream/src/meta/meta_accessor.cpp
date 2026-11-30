#include "nct_core/time.hpp"
#include "nct_deepstream/meta/meta_accessor.hpp"
#include "nct_deepstream/meta/timestamp_retriever.hpp"
#include "../logging.hpp"

#include <nvdsmeta.h>
#include <gstnvdsmeta.h>
#include "nvds_custom_meta_helper.hpp"

namespace nct::ml::meta {
static char FRAME_TELEMETRY_META_NAME[20] = "NCT.FRAME.TELEMETRY";
static char CACHED_FRAME_PROPERTIES_META_NAME[18] = "NCT.CACHED.FRAMES";
static char BATCH_IN_ANALYTICS_BLOCK_START_TIMESTAMP[45] = "NCT.BATCH.IN_ANALYTICS_BLOCK_START_TIMESTAMP";

static auto FRAME_TELEMETRY_META_TYPE = nvds_get_user_meta_type(FRAME_TELEMETRY_META_NAME);
static auto CACHED_FRAME_PROPERTIES_META_TYPE = nvds_get_user_meta_type(CACHED_FRAME_PROPERTIES_META_NAME);
static auto BATCH_START_TIMESTAMP_META_TYPE = nvds_get_user_meta_type(BATCH_IN_ANALYTICS_BLOCK_START_TIMESTAMP);

struct CachedFramesProperties {
  std::shared_ptr<frames::IBatchedFrames> frames;
};

DeepstreamMetaAccessor::DeepstreamMetaAccessor(const adm::IStreamIDResolver &stream_id_resolver,
                                               NvDsBatchMeta *nvds_batch_meta)
    : stream_id_resolver_(stream_id_resolver), nvds_batch_meta_(nvds_batch_meta) {
  if (nvds_batch_meta_ == nullptr) {
    Log::error(LOG_TAG, "Provided buffer is not compatible with Deepstream metadata.");
    throw InvalidBufferError("Buffer is not compatible with Deepstream metadata");
  }
}

BatchMeta DeepstreamMetaAccessor::read() const {
  BatchMeta read_batch_meta({}, nullptr);
  auto batch_size = nvds_batch_meta_->num_frames_in_batch;
  auto frame_meta_list = nvds_batch_meta_->frame_meta_list;
  std::map<UUID, FrameMeta> meta_map;

  for (auto frame_idx = 0; frame_idx < batch_size; frame_idx++) {
    auto nvds_frame_meta = nvds_get_nth_frame_meta(frame_meta_list, frame_idx);
    auto &gst_stream_id = nvds_frame_meta->source_id;
    const auto &stream_id = stream_id_resolver_.get(gst_stream_id);
    auto frame_telemetry = read_frame_telemetry(*nvds_frame_meta);

    if (frame_telemetry.detector) {
      // This means that detector values were previously been set by nct plugins.
      frame_telemetry.detector->value.objects = read_detected_objects(*nvds_frame_meta);
    }

    meta_map.insert(std::make_pair(
        stream_id, FrameMeta{stream_id, frame_telemetry, deepstream::TimestampRetriever::read(*nvds_frame_meta),
                             read_frame_processing_resolution(*nvds_frame_meta),
                             read_frame_original_resolution(*nvds_frame_meta), read_frame_number(nvds_frame_meta)}));
  }

  auto nct_user_meta_frame_properties =
      get_nct_user_meta(nvds_batch_meta_->batch_user_meta_list, CACHED_FRAME_PROPERTIES_META_TYPE);
  if (nct_user_meta_frame_properties != nullptr) {
    auto cached_frame_properties_properties =
        static_cast<CachedFramesProperties *>(nct_user_meta_frame_properties->user_meta_data);
    read_batch_meta = BatchMeta(std::move(meta_map), cached_frame_properties_properties->frames);
  } else {
    read_batch_meta = BatchMeta(std::move(meta_map));
  }

  auto nct_user_meta_timestamp =
      get_nct_user_meta(nvds_batch_meta_->batch_user_meta_list, BATCH_START_TIMESTAMP_META_TYPE);
  if (nct_user_meta_timestamp != nullptr) {
    auto batch_meta_creation_timestamp =
        static_cast<datetime::HighResolutionTimestamp *>(nct_user_meta_timestamp->user_meta_data);
    read_batch_meta.set_creation_timestamp(*batch_meta_creation_timestamp);
  }

  return read_batch_meta;
}

AbsoluteBox read_obj_bbox(NvDsObjectMeta *obj_meta, const Resolution &original_res, const Resolution &processing_res) {
  const auto &box = obj_meta->detector_bbox_info.org_bbox_coords;

  return AbsoluteBox(AbsolutePoint((box.left / original_res.width) * processing_res.width,
                                   (box.top / original_res.height) * processing_res.height),
                     (box.width / original_res.width) * processing_res.width,
                     (box.height / original_res.height) * processing_res.height);
}

void DeepstreamMetaAccessor::update(const BatchMeta &to_merge) {
  auto batch_size = nvds_batch_meta_->num_frames_in_batch;
  auto frame_meta_list = nvds_batch_meta_->frame_meta_list;

  for (auto frame_idx = 0; frame_idx < batch_size; frame_idx++) {
    auto nvds_frame_meta = nvds_get_nth_frame_meta(frame_meta_list, frame_idx);
    auto &gst_stream_id = nvds_frame_meta->source_id;
    const auto &stream_id = stream_id_resolver_.get(gst_stream_id);

    if (to_merge.contains(stream_id)) {
      update(to_merge[stream_id], *nvds_frame_meta);
    }
  }

  if (to_merge.frames == nullptr) return;

  auto nct_user_meta = get_nct_user_meta(nvds_batch_meta_->batch_user_meta_list, CACHED_FRAME_PROPERTIES_META_TYPE);
  if (nct_user_meta == nullptr) {
    nct_user_meta = nvds_acquire_user_meta_from_pool(nvds_batch_meta_);
    nct_user_meta->base_meta.meta_type = CACHED_FRAME_PROPERTIES_META_TYPE;
    nct_user_meta->user_meta_data =
        NVDSCustomMetaHelper<CachedFramesProperties>::create(CachedFramesProperties{to_merge.frames});
    nct_user_meta->base_meta.copy_func = NVDSCustomMetaHelper<CachedFramesProperties>::copy_fn;
    nct_user_meta->base_meta.release_func = NVDSCustomMetaHelper<CachedFramesProperties>::release_fn;
    nvds_add_user_meta_to_batch(nvds_batch_meta_, nct_user_meta);
  } else {
    auto cached_frame_properties_properties = static_cast<CachedFramesProperties *>(nct_user_meta->user_meta_data);
    cached_frame_properties_properties->frames = to_merge.frames;
  }
}

void DeepstreamMetaAccessor::update(const FrameMeta &frame_meta, NvDsFrameMeta &nvds_frame_meta) {
  update(frame_meta.telemetry, nvds_frame_meta);
  nvds_frame_meta.bInferDone = true;
}

void DeepstreamMetaAccessor::update(const TelemetryAnalytics &telemetry_analytics, NvDsFrameMeta &nv_ds_frame_meta) {
  auto nv_ds_telemetry_ptr = get_nct_user_meta(nv_ds_frame_meta.frame_user_meta_list, FRAME_TELEMETRY_META_TYPE);
  if (nv_ds_telemetry_ptr == nullptr) {
    nv_ds_telemetry_ptr = nvds_acquire_user_meta_from_pool(nvds_batch_meta_);
    nv_ds_telemetry_ptr->base_meta.meta_type = FRAME_TELEMETRY_META_TYPE;
    nv_ds_telemetry_ptr->user_meta_data = NVDSCustomMetaHelper<TelemetryAnalytics>::create(TelemetryAnalytics{});
    nv_ds_telemetry_ptr->base_meta.copy_func = NVDSCustomMetaHelper<TelemetryAnalytics>::copy_fn;
    nv_ds_telemetry_ptr->base_meta.release_func = NVDSCustomMetaHelper<TelemetryAnalytics>::release_fn;
    nvds_add_user_meta_to_frame(&nv_ds_frame_meta, nv_ds_telemetry_ptr);
  }

  if (telemetry_analytics.detector) {
    override_detections(telemetry_analytics.detector->value.objects, nv_ds_frame_meta);
  }

  TelemetryAnalytics &current = (*static_cast<TelemetryAnalytics *>(nv_ds_telemetry_ptr->user_meta_data));
  current.merge(telemetry_analytics);
}

template <typename T>
void fill_nvds_bbox(const AbsoluteBox &box, T &nvds_box, const Resolution &original_res,
                    const Resolution &processing_res) {
  nvds_box.top = (static_cast<float>(box.y1) / processing_res.height) * original_res.height;
  nvds_box.left = (static_cast<float>(box.x1) / processing_res.width) * original_res.width;
  nvds_box.width = (static_cast<float>(box.width) / processing_res.width) * original_res.width;
  nvds_box.height = (static_cast<float>(box.height) / processing_res.height) * original_res.height;
}

void DeepstreamMetaAccessor::set_creation_timestamp() {
  auto nct_user_meta = get_nct_user_meta(nvds_batch_meta_->batch_user_meta_list, BATCH_START_TIMESTAMP_META_TYPE);
  if (nct_user_meta == nullptr) {
    const auto buffer_analysis_start_timestamp = datetime::high_resolution_now();
    nct_user_meta = nvds_acquire_user_meta_from_pool(nvds_batch_meta_);
    nct_user_meta->base_meta.meta_type = BATCH_START_TIMESTAMP_META_TYPE;
    nct_user_meta->user_meta_data =
        NVDSCustomMetaHelper<datetime::HighResolutionTimestamp>::create(buffer_analysis_start_timestamp);
    nct_user_meta->base_meta.copy_func = NVDSCustomMetaHelper<datetime::HighResolutionTimestamp>::copy_fn;
    nct_user_meta->base_meta.release_func = NVDSCustomMetaHelper<datetime::HighResolutionTimestamp>::release_fn;
    nvds_add_user_meta_to_batch(nvds_batch_meta_, nct_user_meta);
    Log::debug(LOG_TAG, fmt::format("Buffer analysis start timestamp set to {} us (Unix time)",
                                    buffer_analysis_start_timestamp.time_since_epoch().count()));
  } else {
    const std::string error_msg{
        "DeepstreamMetaAccessor already set the buffer creation timestamp, cannot be set twice!"};
    Log::error(LOG_TAG, error_msg);
    throw NoctuaiError(error_msg);
  }
}

NvDsUserMeta *DeepstreamMetaAccessor::get_nct_user_meta(NvDsUserMetaList *nvds_user_meta_list, NvDsMetaType meta_type) {
  for (auto list_el = nvds_user_meta_list; list_el != nullptr; list_el = list_el->next) {
    auto user_meta = static_cast<NvDsUserMeta *>(list_el->data);
    if (user_meta->base_meta.meta_type == meta_type) {
      return user_meta;
    }
  }

  return nullptr;
}

Resolution DeepstreamMetaAccessor::read_frame_original_resolution(const NvDsFrameMeta &nvds_frame_meta) const {
  return Resolution(nvds_frame_meta.source_frame_width, nvds_frame_meta.source_frame_height);
}

Resolution DeepstreamMetaAccessor::read_frame_processing_resolution(const NvDsFrameMeta &nvds_frame_meta) const {
  return Resolution(PIPELINE_PROCESSING_WIDTH, PIPELINE_PROCESSING_HEIGHT);
}

std::optional<int> DeepstreamMetaAccessor::read_frame_number(NvDsFrameMeta *nvds_frame_meta) const {
  const int frame_number{nvds_frame_meta->frame_num};

  if (frame_number < 0) {
    Log::error(LOG_TAG, fmt::format("Read frame number {} < 0, will not be stored in FrameMeta", frame_number));
    return std::nullopt;
  }

  return frame_number;
}

std::vector<DetectedObject> DeepstreamMetaAccessor::read_detected_objects(const NvDsFrameMeta &nv_ds_frame_meta) const {
  std::vector<DetectedObject> result;

  auto obj_meta_list = nv_ds_frame_meta.obj_meta_list;
  auto original_res = read_frame_original_resolution(nv_ds_frame_meta);
  auto processing_res = read_frame_processing_resolution(nv_ds_frame_meta);

  for (auto list_el = obj_meta_list; list_el != nullptr; list_el = list_el->next) {
    const auto nvds_obj_meta = static_cast<NvDsObjectMeta *>(list_el->data);

    const auto obj_absolute_bbox = read_obj_bbox(nvds_obj_meta, original_res, processing_res);
    const auto obj_relative_bbox = obj_absolute_bbox / processing_res;
    const auto label = static_cast<ObjectLabel>(nvds_obj_meta->class_id);
    const auto &obj_id = nvds_obj_meta->object_id;
    const auto &confidence = nvds_obj_meta->confidence;

    result.emplace_back(DetectedObject{obj_id, label, confidence, obj_absolute_bbox, obj_relative_bbox});
  }

  return result;
}

void DeepstreamMetaAccessor::clear_existing_nvds_detections(NvDsFrameMeta &nv_ds_frame_meta) {
  auto obj_meta_list = nv_ds_frame_meta.obj_meta_list;

  for (auto list_el = obj_meta_list; list_el != nullptr; list_el = list_el->next) {
    nvds_remove_obj_meta_from_frame(&nv_ds_frame_meta, static_cast<NvDsObjectMeta *>(list_el->data));
  }
}

void DeepstreamMetaAccessor::override_detections(const std::vector<DetectedObject> &detections,
                                                 NvDsFrameMeta &nv_ds_frame_meta) {
  clear_existing_nvds_detections(nv_ds_frame_meta);
  const auto original_res = read_frame_original_resolution(nv_ds_frame_meta);
  const auto processing_res = read_frame_processing_resolution(nv_ds_frame_meta);

  std::for_each(detections.begin(), detections.end(),
                [this, &nv_ds_frame_meta, original_res, processing_res](const auto &detection) {
                  auto nvds_object_meta = nvds_acquire_obj_meta_from_pool(nvds_batch_meta_);
                  nvds_object_meta->object_id = detection.id;
                  nvds_object_meta->confidence = detection.confidence;
                  nvds_object_meta->class_id = static_cast<gint>(detection.label);

                  fill_nvds_bbox<NvBbox_Coords>(detection.absolute_box,
                                                nvds_object_meta->detector_bbox_info.org_bbox_coords, original_res,
                                                processing_res);
                  fill_nvds_bbox<NvOSD_RectParams>(detection.absolute_box, nvds_object_meta->rect_params, original_res,
                                                   processing_res);
                  nvds_add_obj_meta_to_frame(&nv_ds_frame_meta, nvds_object_meta, nullptr);
                });
}

TelemetryAnalytics DeepstreamMetaAccessor::read_frame_telemetry(const NvDsFrameMeta &nv_ds_frame_meta) const {
  auto nv_ds_telemetry_ptr = get_nct_user_meta(nv_ds_frame_meta.frame_user_meta_list, FRAME_TELEMETRY_META_TYPE);
  if (nv_ds_telemetry_ptr == nullptr) {
    return TelemetryAnalytics{};
  }

  return TelemetryAnalytics(*static_cast<TelemetryAnalytics *>(nv_ds_telemetry_ptr->user_meta_data));
}

}