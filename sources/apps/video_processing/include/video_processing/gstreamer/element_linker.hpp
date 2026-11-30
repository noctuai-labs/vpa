#pragma once

#include "element.hpp"
#include <memory>

namespace nct::gstreamer {

/**
 * Class that is able to link elements.
 * Operates on the elements that represents some abstraction
 * on raw GStreamer elements (like pipeline blocks).
 */
class ElementLinker {
 public:
  /**
   * Links together two elements which can produce / accept single input / output.
   *
   * Both elements must be a part of the same container.
   *
   * @param producer_element
   * @param consumer_element
   */
  static void link(const IProducerElement &producer_element, IConsumerElement &consumer_element);

  /**
   * Links together the elements with multiple source / sink pads.
   * In order to get successful link both elements have to be placed in the same
   * container element (like pipeline or bin).
   *
   * And the number of sink/source pads must match!
   * The pads will be linked one by one preserving the order of the returned pads.
   *
   * @param producer_element
   * @param consumer_element
   */
  static void link(const IMultiProducerElement &producer_element, IMultiConsumerElement &consumer_element);

  /**
   * Links together two pads.
   * Both elements where they came from must be in the same container.
   * The pad type of the elements must be valid (that relates to internal GStreamer API,
   * GStreamer makes source and sink pads). If the conditions are not met linking will fail.
   *
   * @param source_pad
   * @param sink_pad
   */
  static void link(const IPad &source_pad, IPad &sink_pad);

  static void unlink(const IPad &source_pad, IPad &sink_pad);
};

class LinkingError : public PipelineError {
  using PipelineError::PipelineError;
};
}