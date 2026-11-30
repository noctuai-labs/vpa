#include "nct_jpeg_sink/jpeg_sink_workload.hpp"

#include <nct_administration/context.hpp>
#include <nct_communication/broker.hpp>
#include <nct_communication/telemetry.hpp>
#include <nct_communication/telemetry_builder.hpp>
#include <nct_core/log.hpp>
#include <nct_core/utils/env.hpp>
#include <nct_core/utils/filesystem.hpp>
#include <nct_opencv/frames/frames.hpp>
#include <nct_opencv/frames/transformers/resizer.hpp>

#include <execution>
#include <fmt/format.h>

namespace nct::ml {

namespace {
constexpr std::string_view LOG_TAG = "JpegSinkWorkload";
constexpr std::string_view frame_name_prefix = "frame_";
constexpr int default_frame_number_digits{6};

Telemetry create_telemetry(const std::map<UUID, meta::FrameMeta>::value_type &stream_frame_data) {
  return Telemetry{stream_frame_data.first, adm::Context::get_instance().app_id_provider.get(),
                   stream_frame_data.second.timestamp, communication::TelemetryBuilder::build(stream_frame_data.second),
                   stream_frame_data.second.original_resolution};
}
}

JpegSinkWorkload::JpegSinkWorkload()
    : AWorkload("JpegSinkWorkload"),
      output_dir_(EnvProvider::get("VPA_JPEG_OUT_DIR", "/workspace/output")),
      output_res_(EnvProvider::get("VPA_JPEG_OUT_RES", "1280x720")),
      jpeg_quality_(EnvProvider::get("VPA_JPEG_OUT_QUALITY", 50)),
      frame_number_digits_(std::max(EnvProvider::get("VPA_OFFLINE_FRAME_NAME_DIGITS", default_frame_number_digits),
                                    default_frame_number_digits)) {
  stored_frames_ = std::make_unique<frames::opencv::BatchedFrames>(max_batch_size_, output_res_,
                                                                   frames::buffer::PixelType::UINT8_RGB);
  resizer_ = std::make_unique<frames::opencv::StraightforwardResizer>();
}

void JpegSinkWorkload::initialize() {}

std::optional<meta::BatchMeta> JpegSinkWorkload::process_buffer(IBatchBuffer &batch_buffer) {
  Log::trace(LOG_TAG, "Process buffer");

  static auto &broker = communication::AppBroker::get_instance();
  auto src_frames = batch_buffer.get_frames();
  auto batch_meta = batch_buffer.read_meta();

  resizer_->resize(*src_frames, *stored_frames_, frames::Interpolation::BICUBIC);
  std::for_each(std::execution::par, batch_meta.begin(), batch_meta.end(), [this](const auto &item) {
    TelemetrySerializer serializer;
    const auto telemetry = create_telemetry(item);
    const auto telemetry_serialized{serializer.to_json_string(telemetry)};
    const auto &stream_id = item.first;
    auto &frame = (*stored_frames_)[stream_id];

    if (adm::Context::get_instance().app_mode_provider.get_app_mode() == adm::AppMode::ONLINE) {
      const auto &timestamp = item.second.timestamp;
      const auto time_path = Filesystem::path_from_datetime(timestamp, datetime::TimeResolution::MINUTES);
      const auto relative_dir = Filesystem::path_join(stream_id, time_path);

      const auto meta_path = Filesystem::path_join(relative_dir, datetime::to_string(timestamp) + ".json");
      const auto frame_path = Filesystem::path_join(relative_dir, datetime::to_string(timestamp) + ".jpg");

      Filesystem::save_string(Filesystem::path_join(output_dir_, meta_path), telemetry_serialized);
      frame.save_to_file(Filesystem::path_join(output_dir_, frame_path), jpeg_quality_);

      auto message = communication::NewFrameSaved{stream_id, timestamp, frame_path, meta_path};
      broker.publish(message);
    } else if (adm::Context::get_instance().app_mode_provider.get_app_mode() == adm::AppMode::OFFLINE) {
      const auto frame_name = std::string(frame_name_prefix) + frame_number_to_string(item.second.frame_number);
      const auto meta_path_offline = Filesystem::path_join(stream_id, frame_name + ".json");
      const auto frame_path_offline = Filesystem::path_join(stream_id, frame_name + ".jpg");
      Filesystem::save_string(Filesystem::path_join(output_dir_, meta_path_offline), telemetry_serialized);
      frame.save_to_file(Filesystem::path_join(output_dir_, frame_path_offline), jpeg_quality_);
    } else {
      throw NoctuaiError("Not supported AppMode");
    }
  });

  return std::nullopt;
}

std::string JpegSinkWorkload::frame_number_to_string(const std::optional<int> &frame_number) {
  if (!frame_number.has_value()) {
    const std::string empty_number_message{"Want to get frame number but it is empty"};
    Log::error(LOG_TAG, empty_number_message);
    throw NoctuaiError(empty_number_message);
  }

  const auto frame_as_string{std::to_string(*frame_number)};
  if (frame_as_string.size() > frame_number_digits_) {
    const std::string too_many_digits_message{fmt::format(
        "Frame number cannot have more than {} digits. Got frame number = {}", frame_number_digits_, frame_as_string)};
    Log::error(LOG_TAG, too_many_digits_message);
    throw NoctuaiError(too_many_digits_message);
  }

  const int missing_zeros = frame_number_digits_ - frame_as_string.size();
  std::string missing_zeros_str(missing_zeros, '0');

  return missing_zeros_str + frame_as_string;
}

}