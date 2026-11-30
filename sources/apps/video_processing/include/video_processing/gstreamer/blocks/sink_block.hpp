#pragma once
#include <vector>

#include "video_processing/gstreamer/element.hpp"
#include "video_processing/gstreamer/simple_element.hpp"
#include "video_processing/configs/sink.hpp"

#include "video_processing/gstreamer/blocks/common_plugins/tee.hpp"
#include "video_processing/gstreamer/blocks/common_plugins/queue.hpp"
#include "video_processing/gstreamer/blocks/common_plugins/nvvideoconvert.hpp"

#include "video_processing/gstreamer/blocks/components/sinks/fakesink.hpp"
#include "video_processing/gstreamer/blocks/components/sinks/screen_sink.hpp"
#include "video_processing/gstreamer/blocks/components/sinks/nvdsosd.hpp"
#include "video_processing/gstreamer/blocks/components/sinks/nvmultistreamtiler.hpp"
#include "video_processing/gstreamer/blocks/components/sinks/selector.hpp"

#include "components/sink.hpp"
#include "video_processing/gstreamer/blocks/components/sinks/rtsp_sink.hpp"
#include <nct_communication/broker.hpp>
#include <nct_core/pipeline/pipeline.hpp>
#include <nct_core/camera_info.hpp>
#include <nct_core/task.hpp>

namespace nct::gstreamer {

class ASinkBlock : public SimpleBinElement, public virtual IConsumerElement {
 public:
  explicit ASinkBlock(const uint32_t queue_size = 10, const QueueLeakyType leaky_type = QueueLeakyType::Downstream);

  std::shared_ptr<IPad> get_sink_pad() const override;

 protected:
  Queue sink_queue_;
  std::shared_ptr<IPad> sink_pad_;
};

class FakeSinkBlock : public virtual ASinkBlock {
 public:
  FakeSinkBlock();

 private:
  Fakesink fakesink_;
};

// TODO: Make it a template
class SingleScreenSink : public SimpleBinElement, public virtual IConsumerElement {
 public:
  SingleScreenSink();

  std::shared_ptr<IPad> get_sink_pad() const override { return sink_pad_; }

 private:
  std::shared_ptr<IPad> sink_pad_;

  Queue queue_;
  Nvvideoconvert nvvideoconvert_;
  Nvdsosd osd_;
  ScreenSink screen_sink_;
};

class SingleRTSPSink : public SimpleBinElement, public virtual IConsumerElement {
 public:
  explicit SingleRTSPSink(const std::string &uri);

  std::shared_ptr<IPad> get_sink_pad() const override { return sink_pad_; }

 private:
  std::shared_ptr<IPad> sink_pad_;

  Queue queue_;
  Nvvideoconvert nvvideoconvert_;
  Nvdsosd osd_;
  RTSPSink rtsp_sink_;
};

class SeparatedScreenSinkBlock : public ASinkBlock {
 public:
  SeparatedScreenSinkBlock();

 private:
  struct ConnectedSink {
    std::shared_ptr<IPad> demuxer_pad;
    std::shared_ptr<SingleScreenSink> sink;
  };

  std::mutex mutex_;
  Nvstreamdemux nvstreamdemux_;
  std::map<UUID, ConnectedSink> sinks_;
  communication::BrokerConnection broker_connection_;

  void on_source_status_changed(const communication::SourceStatus &source_status);
  void on_source_added(const UUID &stream_id, StreamID gst_stream_id);
  void on_source_removed(const UUID &stream_id, StreamID gst_stream_id);
};

class TiledScreenSinkBlock : public ASinkBlock {
 public:
  TiledScreenSinkBlock();

 private:
  uint32_t num_streams_ = 0;
  StreamTilerSettings tiler_settings_;
  NvMultiStreamTiler nvmultistream_tiler_;
  Nvdsosd nvdsosd_;
  ScreenSink screen_sink_;
  communication::BrokerConnection broker_connection_;

  void on_source_status_changed(const communication::SourceStatus &source_status);
  void on_source_added();
  void on_source_removed();

  void configure();
};

class RTSPSinkBlock : public ASinkBlock {
 public:
  RTSPSinkBlock();

 private:
  struct ConnectedSink {
    std::shared_ptr<IPad> demuxer_pad;
    std::shared_ptr<SingleRTSPSink> sink;
  };

  std::string streamer_uri;
  std::mutex mutex_;
  Nvstreamdemux nvstreamdemux_;
  std::map<UUID, ConnectedSink> sinks_;
  communication::BrokerConnection broker_connection_;

  void on_source_status_changed(const communication::SourceStatus &source_status);
  void on_source_added(const UUID &stream_id, StreamID gst_stream_id);
  void on_source_removed(const UUID &stream_id, StreamID gst_stream_id);
};

class JPEGFileSink : public SimpleSISOElement {
 public:
  JPEGFileSink() : SimpleSISOElement(factory_name) {}

  constexpr static std::string_view factory_name = "noctuai_jpeg_sink";
};

class JPEGFileSinkBlock : public ASinkBlock {
 public:
  JPEGFileSinkBlock(const QueueLeakyType leaky_type);

 private:
  JPEGFileSink jpeg_file_sink_;
  Fakesink fakesink_;
};

class SinkBlockFactory {
 public:
  static std::unique_ptr<ASinkBlock> create(const PipelineSettings &settings);
};

}