#pragma once

#include <vector>
#include <map>
#include <string>
#include <memory>

#include <gst/gst.h>

#include "video_processing/utils.hpp"
#include "video_processing/gstreamer/pad.hpp"
#include "video_processing/gstreamer/callbacks/pad_added_callback.hpp"

namespace nct::gstreamer {

using PadsVector = std::vector<std::shared_ptr<IPad>>;
class Pipeline;
class IBinElement;

/**
 * The main interface of every GStreamer element that.
 * This provides the level of abstraction over GStremer API interactions.
 */
class IElement {
 public:
  virtual ~IElement() = default;
  /**
   * Retrieves the static pad by name.
   * Static pads are those which always exist in the element, no matter of its state.
   * Those are called "Always pads" in the GStreamer DOC, but the function to retreive them is
   * called "gst_element_get_static_pad", hence the name of this method.
   *
   * For more information about always pads, please refer to:
   * https://gstreamer.freedesktop.org/documentation/application-development/basics/pads.html?gi-language=c#pads
   *
   * @param pad_name
   * @return Wrapper over the GStreamerPad.
   */
  [[nodiscard]] virtual std::shared_ptr<IPad> get_static_pad(const std::string &pad_name) const = 0;

  /**
   *
   * @param pad_name
   * @return
   */
  [[nodiscard]] virtual std::shared_ptr<IPad> get_request_pad(const std::string &pad_name) const = 0;

  /**
   * Retrive the element name given by GStreamer.
   * User can specify the name of the element during its creation
   * (if there are no duplicates in the GStreamer's engine the element will be
   * given the name, otherwise GStreamer will generate new one).
   *
   * @return name
   */
  [[nodiscard]] virtual std::string get_name() const = 0;

  /**
   * Gets the raw GStreamer element pointer,
   *
   * This method breaks the nice encapsulation, but GStreamer API operates on raw pointers
   * and there are a few classes that require access to the raw pointer of the element.
   * It was considered to make a few exceptions for those classes and mark them as a friends,
   * but it escalated list of classes that need it quickly.
   *
   * The called must not release the raw pointer!
   * @return
   */
  [[nodiscard]] virtual GstElement *get_gst_element_ptr() const = 0;

  /**
   * The set property interface methods,
   * Due to the fact that IElement is an interface, C++ cannot use the template (generic) method here.
   * This is not allowed - it would require for the compiler to generate an infinite number of methods :)
   *
   * So, the set_property method is overloaded with different types, that can be used here.
   * @param property_name
   * @param value
   */
  virtual void set_property(const std::string_view &property_name, const std::string &value) = 0;
  virtual void set_property(const std::string_view &property_name, bool value) = 0;
  virtual void set_property(const std::string_view &property_name, int value) = 0;
  virtual void set_property(const std::string_view &property_name, float value) = 0;

  /**
   * Registers the callback on the PAD_ADDED GStreamer Signal
   *
   * The functor is a shared_ptr, so it's guaranteed that if the pad_added_callback will
   * be invoked the functor object will be still alive.
   * @param pad_added_callback_functor
   */
  [[nodiscard]] virtual CallbackID add_pad_added_callback(std::shared_ptr<IPadAddedCallbackFunctor> pad_added_callback_functor) = 0;

  virtual void on_pad_added_callback(std::function<void(IElement&, IPad&)> on_pad_added) = 0;

  /**
   * Removes previously added PAD_ADDED Gstreamer callback signal.
   * @param callback_id
   */
  virtual void remove_pad_added_callback(CallbackID callback_id) = 0;

  /**
   * Method to be called on successful added element to the pipeline.
   */
  virtual void on_added_to_pipeline(Pipeline &pipeline) = 0;

  virtual void start() = 0;

  virtual void stop() = 0;

  virtual void disable_callbacks() = 0;
};

/**
 * The implementation of the IElement wrapper over GStreamer resource.
 * Due the fact, that some GStreamer resources cannot be destroyed by the user
 * (This is true, for the elements we will create, and add them to the pipeline).
 * We shouldn't be releasing the GStreamer native handles.
 *
 * This implementation takes such a pointer, that shouldn't be destroyed at the end of the wrapper lifecycle.
 */
class ElementReference : public IElement {
 public:
  explicit ElementReference(GstElement *element_ptr);

  [[nodiscard]] std::shared_ptr<IPad> get_static_pad(const std::string &pad_name) const override;
  [[nodiscard]] std::shared_ptr<IPad> get_request_pad(const std::string &pad_name) const override;
  [[nodiscard]] std::string get_name() const override;
  [[nodiscard]] GstElement *get_gst_element_ptr() const override;

  void set_property(const std::string_view &property_name, const std::string &value) override;
  void set_property(const std::string_view &property_name, bool value) override;
  void set_property(const std::string_view &property_name, int value) override;
  void set_property(const std::string_view &property_name, float value) override;
  void start() override;
  void stop() override;
  void disable_callbacks() override;

  [[nodiscard]] CallbackID add_pad_added_callback(std::shared_ptr<IPadAddedCallbackFunctor> pad_added_callback_functor) override;
  void on_pad_added_callback(std::function<void(IElement&, IPad&)> on_pad_added) override;

  void remove_pad_added_callback(CallbackID callback_id) override;
  void on_added_to_pipeline(Pipeline &pipeline) override;
 protected:
  GstElement *element_ptr;
 private:
  std::string name;
  PadAddedCallbackManager pad_added_callback_manager;
  CallbackID pad_added_callback_id = UNUSED_CALLBACK_ID;
};

/**
 * An interface for an element that is producing single output stream of data.
 * Element with single source pad.
 */
class IProducerElement {
 public:
  virtual ~IProducerElement() = default;
  [[nodiscard]] virtual std::shared_ptr<IPad> get_source_pad() const = 0;
};

/**
 * The interface for an element that is producing outputs on multiple pads.
 * Element with multiple source pads
 */
class IMultiProducerElement {
 public:
  virtual ~IMultiProducerElement() = default;
  [[nodiscard]] virtual PadsVector get_source_pads() const = 0;
};

/**
 * The interface for an element that is able to consume single data stream.
 * The element has single sink pad.
 */
class IConsumerElement {
 public:
  virtual ~IConsumerElement() = default;
  [[nodiscard]] virtual std::shared_ptr<IPad> get_sink_pad() const = 0;
};

/**
 * The interface for an element that is able to consume data streams from multiple inputs.
 * The element has multiple sink pads.
 */
class IMultiConsumerElement {
 public:
  virtual ~IMultiConsumerElement() = default;
  [[nodiscard]] virtual PadsVector get_sink_pads() const = 0;
};

class IFilterElement : public virtual IElement, public virtual IProducerElement, public virtual IConsumerElement {
 public:

};

/**
 * An interface for a element which can be inserted directly into the main pipeline.
 * This is mainly designed to be implemented by main pipeline functional components
 * like: SinkBlock, SourceBlock, MuxerBlock and so on.
 */
class IPipelineComponent {
 public:
  virtual ~IPipelineComponent() = default;
  virtual void add_to_pipeline(IBinElement& pipeline_bin) = 0;
  virtual void remove_from_pipeline(IBinElement& pipeline_bin) = 0;
};

class ElementChangeStateError : public PipelineError {
  using PipelineError::PipelineError;
};

class ElementConstructionError : public PipelineError {
  using PipelineError::PipelineError;
};

class PadNotFoundError : public PipelineError {
  using PipelineError::PipelineError;
};
}