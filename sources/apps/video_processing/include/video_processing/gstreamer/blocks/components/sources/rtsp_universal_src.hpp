#pragma once
#include "video_processing/gstreamer/element.hpp"
#include "video_processing/gstreamer/simple_element.hpp"

#include "video_processing/gstreamer/blocks/components/source.hpp"
#include "video_processing/gstreamer/blocks/common_plugins/nvvideoconvert.hpp"
#include "nvurisrcbin.hpp"
#include "video_processing/gstreamer/blocks/common_plugins/capsfilter.hpp"
#include "video_processing/gstreamer/blocks/common_plugins/identity.hpp"
#include <nct_core/stream.hpp>
#include <nct_settings/processing.hpp>
#include <nct_gstreamer/sources/src_fps.hpp>

namespace nct::gstreamer {

class RtspURIDecodeSrc : public SimpleBinElement, public virtual ISource {
 public:
  explicit RtspURIDecodeSrc(const UUID &stream_uuid, const StreamSettings &stream_settings);

  ~RtspURIDecodeSrc();
  RtspURIDecodeSrc(const RtspURIDecodeSrc &) = delete;
  RtspURIDecodeSrc(RtspURIDecodeSrc &&) = delete;
  RtspURIDecodeSrc &operator=(const RtspURIDecodeSrc &) = delete;
  RtspURIDecodeSrc &operator=(RtspURIDecodeSrc &&) = delete;

  [[nodiscard]] std::shared_ptr<IPad> get_source_pad() const override;
  void add_to_pipeline(IBinElement &pipeline_bin) override;
  void remove_from_pipeline(IBinElement &pipeline_bin) override;

  void reset() override;

 private:
  UUID camera_uuid_;
  StreamFPSFilter fps_filter_;
  StreamSettings stream_settings_;

  std::unique_ptr<Nvurisrcbin> nvurisrcbin_;
  Queue queue_;

  std::shared_ptr<IPad> source_pad_;
  std::shared_ptr<IPad> queue_sink_pad_;

  std::optional<std::reference_wrapper<Pipeline>> pipeline_;
  gulong fps_filter_probe_id_;
  gulong source_pad_probe_id_;
  void create_src_element();
  void on_src_element_pad_available(IPad &new_pad);
};
}