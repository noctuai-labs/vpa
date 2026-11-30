#include "video_processing/gstreamer/blocks/source_block.hpp"
#include "video_processing/gstreamer/element_factory.hpp"
#include "video_processing/gstreamer/element_linker.hpp"

#include <nct_core/log.hpp>
#include <nct_core/utils/env.hpp>
#include <fmt/format.h>

namespace nct::gstreamer {

constexpr std::string_view LOG_TAG = "SourceBlock";

SourceBlock::SourceBlock(const settings::Processing &processing_settings)
    : SimpleBinElement(ElementNameFactory::create("SourceBlock")),
      stream_muxer_(StreamMuxerConfig{40}),
      app_ctx_(adm::Context::get_instance()),
      app_broker_(communication::AppBroker::get_instance()) {
  SimpleBinElement::add_child_element(stream_muxer_);
  source_pad_ = SimpleBinElement::add_ghost_pad(*stream_muxer_.get_source_pad(), PAD_NAME_DEFAULT_SOURCE);
}

void SourceBlock::add_stream(const UUID &stream_uuid, const StreamSettings &stream_settings) {
  auto source = std::make_shared<RtspURIDecodeSrc>(stream_uuid, stream_settings);
  sources_.emplace(std::make_pair(stream_uuid, source));

  SimpleBinElement::add_child_element(*source);
  stream_muxer_.add_source(stream_uuid, source);

  source->start();
  app_broker_.publish(
      communication::StreamStatus{stream_uuid, app_ctx_.app_id_provider.get(), StreamState::CONNECTING});
}

void SourceBlock::remove_stream(const UUID &stream_uuid) {
  auto source_it = sources_.find(stream_uuid);

  if (source_it == sources_.end()) {
    Log::warn(LOG_TAG, fmt::format("Cannot remove stream [uuid: {}] is not present.", stream_uuid));
    return;
  }

  auto &source = source_it->second;
  source->stop();
  stream_muxer_.remove_source(stream_uuid);
  SimpleBinElement::remove_child_element(*source);

  sources_.erase(source_it);
  app_broker_.publish(communication::StreamStatus{stream_uuid, app_ctx_.app_id_provider.get(), StreamState::REMOVED});
}

std::shared_ptr<IPad> SourceBlock::get_source_pad() const { return source_pad_; }

bool SourceBlock::has_stream(const UUID &stream_uuid) const { return sources_.contains(stream_uuid); }

size_t SourceBlock::get_current_sources_num() const { return sources_.size(); }

void SourceBlock::reset_stream(const UUID &stream_uuid) {
  Log::info(LOG_TAG, fmt::format("Attempting to reset source: {}", stream_uuid));
  auto source_it = sources_.find(stream_uuid);

  if (source_it == sources_.end()) {
    throw InvalidArgument(fmt::format("Source block does not have stream, uuid: {}", stream_uuid));
  }

  stream_muxer_.reset_source(stream_uuid);
  source_it->second->reset();
  app_broker_.publish(
      communication::StreamStatus{stream_uuid, app_ctx_.app_id_provider.get(), StreamState::CONNECTING});
}

}