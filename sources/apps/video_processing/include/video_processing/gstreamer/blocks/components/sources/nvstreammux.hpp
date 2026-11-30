#pragma once
#include "video_processing/gstreamer/blocks/components/stream_muxer.hpp"
#include "video_processing/gstreamer/blocks/components/source.hpp"
#include "video_processing/gstreamer/simple_element.hpp"

#include <deque>
#include <mutex>

namespace nct::gstreamer {

class Nvstreammux : public SimpleElement, public virtual IProducerElement {
 public:
  explicit Nvstreammux(const StreamMuxerConfig &config = {}, const std::string &name = "");
  ~Nvstreammux();
  
  [[nodiscard]] std::shared_ptr<IPad> get_source_pad() const override;

  void add_source(UUID source_id, std::shared_ptr<ISource> source);
  void remove_source(const UUID &source_id);
  void reset_source(const UUID &source_id);

 private:
  static constexpr std::string_view FACTORY_NAME_NVSTREAMMUX = "nvstreammux";
  inline const static char *PAD_PREFIX_SINK = "sink_";

  std::shared_ptr<IPad> source_pad;
  std::mutex mutex;

  struct ConnectedSource {
    std::shared_ptr<ISource> source;
    std::shared_ptr<IPad> sink_pad;
    uint32_t source_index;
  };

  std::map<std::string, ConnectedSource> connected_sources;
  uint32_t next_source_id_{0};
  gulong valid_buffer_probe_id_;
};
}