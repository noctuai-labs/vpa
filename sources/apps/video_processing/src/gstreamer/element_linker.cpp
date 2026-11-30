#include "video_processing/gstreamer/element_linker.hpp"

#include <nct_core/log.hpp>
#include <fmt/format.h>

using namespace nct::gstreamer;

constexpr std::string_view LOG_TAG = "ElementLinker";

void ElementLinker::link(const IMultiProducerElement &producer_element, IMultiConsumerElement &consumer_element) {
  const auto source_pads = producer_element.get_source_pads();
  const auto sink_pads = consumer_element.get_sink_pads();

  if (source_pads.size() != sink_pads.size()) {
    Log::error(LOG_TAG,
               fmt::format("Cannot link elements which sink/source pads count does not match {} vs {}",
                           source_pads.size(),
                           sink_pads.size()));
    throw LinkingError("Sink/source pads count does not match");
  }

  auto pads_count = sink_pads.size();
  for (auto i = 0; i < pads_count; i++) {
    sink_pads[i]->link_to_source(*source_pads[i]);
  }
}

void ElementLinker::link(const IPad &source_pad, IPad &sink_pad) {
  sink_pad.link_to_source(source_pad);
}

void ElementLinker::link(const IProducerElement &producer_element, IConsumerElement &consumer_element) {
  const auto source_pad = producer_element.get_source_pad();
  const auto sink_pad = consumer_element.get_sink_pad();

  sink_pad->link_to_source(*source_pad);
}

void ElementLinker::unlink(const IPad &source_pad, IPad &sink_pad) {
  sink_pad.unlink_from_source(source_pad);
}
