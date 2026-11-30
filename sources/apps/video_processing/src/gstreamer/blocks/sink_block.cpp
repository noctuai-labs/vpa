#include "video_processing/gstreamer/blocks/sink_block.hpp"
#include "video_processing/gstreamer/blocks/components/sinks/rtsp_sink.hpp"
#include "video_processing/gstreamer/element_linker.hpp"
#include "video_processing/gstreamer/element_factory.hpp"

#include <nct_core/exceptions/pipeline.hpp>
#include <nct_administration/context.hpp>
#include <fmt/format.h>
#include <fmt/ostream.h>

namespace nct::gstreamer {

namespace {
constexpr std::string_view LOG_TAG = "SinkBlock";
constexpr uint32_t default_tiled_screen_sink_queue_size{1};
constexpr uint32_t default_jpeg_file_sink_queue_size{1};
}

ASinkBlock::ASinkBlock(const uint32_t queue_size, const QueueLeakyType leaky_type)
    : sink_queue_(ElementNameFactory::create("SinkQueue"), queue_size, leaky_type) {
  SimpleBinElement::add_child_element(sink_queue_);
  sink_pad_ = SimpleBinElement::add_ghost_pad(*sink_queue_.get_sink_pad(), PAD_NAME_DEFAULT_SINK);
}

std::shared_ptr<IPad> ASinkBlock::get_sink_pad() const { return sink_pad_; }

FakeSinkBlock::FakeSinkBlock() : ASinkBlock() {
  SimpleBinElement::add_child_element(fakesink_);
  ElementLinker::link(sink_queue_, fakesink_);
}

std::unique_ptr<ASinkBlock> SinkBlockFactory::create(const PipelineSettings &settings) {
  using settings::SinkMode;

  switch (settings.sink.mode) {
    case SinkMode::NONE:
      return std::make_unique<FakeSinkBlock>();
    case SinkMode::SCREEN_TILED:
      return std::make_unique<TiledScreenSinkBlock>();
    case SinkMode::SCREEN_SEPARATED:
      return std::make_unique<SeparatedScreenSinkBlock>();
    case SinkMode::RTSP_H264:
      return std::make_unique<RTSPSinkBlock>();
    case SinkMode::JPEG_FILE:
      const QueueLeakyType leaky_type =
          (settings.processing.input_live ? QueueLeakyType::Downstream : QueueLeakyType::None);
      return std::make_unique<JPEGFileSinkBlock>(leaky_type);
  }

  return nullptr;
}

TiledScreenSinkBlock::TiledScreenSinkBlock() : ASinkBlock(default_tiled_screen_sink_queue_size) {
  SimpleBinElement::add_child_element(nvmultistream_tiler_);
  SimpleBinElement::add_child_element(nvdsosd_);
  SimpleBinElement::add_child_element(screen_sink_);

  ElementLinker::link(sink_queue_, nvmultistream_tiler_);
  ElementLinker::link(nvmultistream_tiler_, nvdsosd_);
  ElementLinker::link(nvdsosd_, screen_sink_);

  broker_connection_ = communication::AppBroker::get_instance().on_source_status_changed(
      [this](const communication::SourceStatus &msg) { on_source_status_changed(msg); });
}

void TiledScreenSinkBlock::on_source_status_changed(const communication::SourceStatus &source_status) {
  Log::debug(LOG_TAG, fmt::format("On source status changed: [{}]", source_status));

  using communication::SourceState;
  switch (source_status.state) {
    case SourceState::Added:
      on_source_added();
      break;
    case SourceState::Removed:
      on_source_removed();
      break;
    default:
      break;
  }
}

void TiledScreenSinkBlock::on_source_added() {
  num_streams_++;

  configure();
}

void TiledScreenSinkBlock::on_source_removed() {
  num_streams_--;

  configure();
}

void TiledScreenSinkBlock::configure() {
  auto get_predicted_edge_size = [](int n_streams) -> int { return std::ceil(std::sqrt(n_streams)); };

  auto tiler_N = std::max(get_predicted_edge_size(num_streams_), 1);

  auto new_tiler_settings = StreamTilerSettings{Resolution(1920, 1080), tiler_N, tiler_N};

  if (new_tiler_settings != tiler_settings_) {
    nvmultistream_tiler_.reconfigure(new_tiler_settings);
    tiler_settings_ = new_tiler_settings;
  }
}

SeparatedScreenSinkBlock::SeparatedScreenSinkBlock() : ASinkBlock() {
  SimpleBinElement::add_child_element(nvstreamdemux_);

  ElementLinker::link(sink_queue_, nvstreamdemux_);

  broker_connection_ = communication::AppBroker::get_instance().on_source_status_changed(
      [this](const communication::SourceStatus &msg) { on_source_status_changed(msg); });
}

void SeparatedScreenSinkBlock::on_source_status_changed(const communication::SourceStatus &source_status) {
  Log::debug(LOG_TAG, fmt::format("On source status changed: [{}]", source_status));

  using communication::SourceState;
  switch (source_status.state) {
    case SourceState::Added:
      on_source_added(source_status.stream_id, source_status.gst_stream_id);
      break;
    case SourceState::Removed:
      on_source_removed(source_status.stream_id, source_status.gst_stream_id);
      break;
    default:
      break;
  }
}

void SeparatedScreenSinkBlock::on_source_added(const UUID &stream_id, StreamID gst_stream_id) {
  auto lg = std::lock_guard(mutex_);
  if (sinks_.contains(stream_id)) {
    Log::warn(LOG_TAG, "Sink already connected - skipping");
  }

  auto screen_sink = std::make_shared<SingleScreenSink>();
  SimpleBinElement::add_child_element(*screen_sink);

  auto demuxer_pad = nvstreamdemux_.get_request_pad(fmt::format("src_{}", gst_stream_id));
  ElementLinker::link(*demuxer_pad, *screen_sink->get_sink_pad());

  sinks_[stream_id] = ConnectedSink{demuxer_pad, screen_sink};
  screen_sink->start();
}

void SeparatedScreenSinkBlock::on_source_removed(const UUID &stream_id, StreamID gst_stream_id) {
  auto lg = std::lock_guard(mutex_);

  auto connected_source_it = sinks_.find(stream_id);
  if (connected_source_it == sinks_.end()) {
    Log::warn(LOG_TAG, fmt::format("Attempt to remove source, that was not present. Dropping message"));
    return;
  }

  auto &connected_source = connected_source_it->second;
  connected_source.sink->stop();

  ElementLinker::unlink(*connected_source.demuxer_pad, *connected_source.sink->get_sink_pad());

  sinks_.erase(connected_source_it);
}

SingleScreenSink::SingleScreenSink() : SimpleBinElement(), queue_("q1", 1, QueueLeakyType::Downstream) {
  SimpleBinElement::add_child_element(queue_);
  SimpleBinElement::add_child_element(nvvideoconvert_);
  SimpleBinElement::add_child_element(osd_);
  SimpleBinElement::add_child_element(screen_sink_);

  ElementLinker::link(queue_, nvvideoconvert_);
  ElementLinker::link(nvvideoconvert_, osd_);
  ElementLinker::link(osd_, screen_sink_);

  sink_pad_ = SimpleBinElement::add_ghost_pad(*queue_.get_sink_pad(), PAD_NAME_DEFAULT_SINK);
}

RTSPSinkBlock::RTSPSinkBlock() : ASinkBlock() {
  SimpleBinElement::add_child_element(nvstreamdemux_);

  ElementLinker::link(sink_queue_, nvstreamdemux_);

  broker_connection_ = communication::AppBroker::get_instance().on_source_status_changed(
      [this](const communication::SourceStatus &msg) { on_source_status_changed(msg); });
}

void RTSPSinkBlock::on_source_added(const UUID &stream_id, StreamID gst_stream_id) {
  auto lg = std::lock_guard(mutex_);
  if (sinks_.contains(stream_id)) {
    Log::warn(LOG_TAG, "Sink already connected - skipping");
  }

  auto rtsp_sink =
      std::make_shared<SingleRTSPSink>(fmt::format("rtsp://nct-dev-nct-rtsp-server-1:8554/vpa/{}", stream_id));
  SimpleBinElement::add_child_element(*rtsp_sink);

  auto demuxer_pad = nvstreamdemux_.get_request_pad(fmt::format("src_{}", gst_stream_id));
  ElementLinker::link(*demuxer_pad, *rtsp_sink->get_sink_pad());

  sinks_[stream_id] = ConnectedSink{demuxer_pad, rtsp_sink};
  rtsp_sink->start();
}

void RTSPSinkBlock::on_source_status_changed(const communication::SourceStatus &source_status) {
  Log::debug(LOG_TAG, fmt::format("On source status changed: [{}]", source_status));

  using communication::SourceState;
  switch (source_status.state) {
    case SourceState::Added:
      on_source_added(source_status.stream_id, source_status.gst_stream_id);
      break;
    case SourceState::Removed:
      on_source_removed(source_status.stream_id, source_status.gst_stream_id);
      break;
    default:
      break;
  }
}

void RTSPSinkBlock::on_source_removed(const UUID &stream_id, StreamID gst_stream_id) {
  auto lg = std::lock_guard(mutex_);

  auto connected_source_it = sinks_.find(stream_id);
  if (connected_source_it == sinks_.end()) {
    Log::warn(LOG_TAG, fmt::format("Attempt to remove source, that was not present. Dropping message"));
    return;
  }

  auto &connected_source = connected_source_it->second;
  connected_source.sink->stop();

  ElementLinker::unlink(*connected_source.demuxer_pad, *connected_source.sink->get_sink_pad());

  sinks_.erase(connected_source_it);
}

SingleRTSPSink::SingleRTSPSink(const std::string &uri)
    : SimpleBinElement(uri),
      rtsp_sink_(RTSPSinkSettings{RTSPOutputSettings{uri, 2000}, H264EncodingSettings{2048}}),
      queue_(ElementNameFactory::create("RTSP_Sink_queue"), 1, QueueLeakyType::Downstream) {
  SimpleBinElement::add_child_element(queue_);
  SimpleBinElement::add_child_element(nvvideoconvert_);
  SimpleBinElement::add_child_element(osd_);
  SimpleBinElement::add_child_element(rtsp_sink_);

  ElementLinker::link(queue_, nvvideoconvert_);
  ElementLinker::link(nvvideoconvert_, osd_);
  ElementLinker::link(osd_, rtsp_sink_);

  sink_pad_ = SimpleBinElement::add_ghost_pad(*queue_.get_sink_pad(), PAD_NAME_DEFAULT_SINK);
}

JPEGFileSinkBlock::JPEGFileSinkBlock(const QueueLeakyType leaky_type)
    : ASinkBlock(default_jpeg_file_sink_queue_size, leaky_type) {
  SimpleBinElement::add_child_element(jpeg_file_sink_);
  SimpleBinElement::add_child_element(fakesink_);

  ElementLinker::link(sink_queue_, jpeg_file_sink_);
  ElementLinker::link(jpeg_file_sink_, fakesink_);
}
}