#pragma once

#include <string>
#include <vector>
#include <memory>
#include <gst/gst.h>
#include "video_processing/gstreamer/element.hpp"

namespace nct::gstreamer {

/**
 * Interface for a bin element.
 * Bin elements are those which can have multiple child elements inside.
 * They often aggregate elements into functional blocks.
 *
 * Dealing with bin elements often can be considered like this:
 * 1. Add multiple child elements
 * 2. Link the child elements with each other (except from the edge ones).
 * 3. Create ghost pads of the edge elements and transfer them to bin.
 */
class IBinElement : public virtual IElement {
 public:
  /**
   * A method which puts the child element inside the bin.
   * Note: In order to link elements inside bin you must be aware that elements MUST be placed
   * in the same bin (pipeline is also treated like a bin).
   * @param child_element
   */
  virtual void add_child_element(IElement& child_element) = 0;

  /**
   * Removes the previously added element to the pipeline.
   * If element to remove is not a direct child of the bin,
   * this method will throw an exception.
   *
   * @param child_element
   */
  virtual void remove_child_element(IElement& child_element) = 0;

  /**
   * Creates the ghost pad on the Bin element from the given Pad.
   *
   * The element which the Pad came from MUST be a direct child of the Bin element.
   * It returns the wrapper to the freshly created wrapper for a pad.
   *
   * @param pad_to_publish Pad wrapper to be transfered as a ghost pad.
   * @param name Name for the created ghost pad
   * @return Newly created ghost pad wrapper
   */
  virtual std::unique_ptr<IPad> add_ghost_pad(IPad& pad_to_publish, const std::string& name)  = 0;
};

class ElementAddingError : public PipelineError {
  using PipelineError::PipelineError;
};

class ElementRemovingError : public PipelineError {
  using PipelineError::PipelineError;
};

class PadGhostingError : public PipelineError {
  using PipelineError::PipelineError;
};
}