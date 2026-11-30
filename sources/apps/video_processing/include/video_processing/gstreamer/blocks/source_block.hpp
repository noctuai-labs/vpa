#pragma once

#include <vector>
#include <memory>

#include "video_processing/gstreamer/pad.hpp"
#include "video_processing/gstreamer/element.hpp"
#include "video_processing/gstreamer/bin.hpp"

#include "video_processing/gstreamer/blocks/source_block.hpp"

#include "components/sources/rtsp_universal_src.hpp"
#include "components/sources/nvstreammux.hpp"

#include "components/source.hpp"
#include <nct_core/camera_info.hpp>
#include <nct_core/stream.hpp>
#include <nct_settings/processing.hpp>
#include <nct_administration/context.hpp>

namespace nct::gstreamer {

class SourceBlock : public SimpleBinElement, public IProducerElement {
 public:
  explicit SourceBlock(const settings::Processing &processing_settings);

  void add_stream(const UUID &stream_uuid, const StreamSettings &stream_settings);
  void remove_stream(const UUID &stream_uuid);
  bool has_stream(const UUID &stream_uuid) const;
  size_t get_current_sources_num() const;
  void reset_stream(const UUID &stream_uuid);

  std::shared_ptr<IPad> get_source_pad() const override;

 private:
  Nvstreammux stream_muxer_;
  std::shared_ptr<IPad> source_pad_;
  std::unordered_map<UUID, std::shared_ptr<ISource>> sources_;

  adm::Context &app_ctx_;
  communication::AppBroker &app_broker_;
};

}