#pragma once
#include <string>
#include <gst/gst.h>

#include "video_processing/gstreamer/callbacks/buffer_proble_callback.hpp"
#include "video_processing/utils.hpp"

namespace nct::gstreamer {
constexpr auto PAD_NAME_DEFAULT_SINK = "sink";
constexpr auto PAD_NAME_DEFAULT_SOURCE  = "src";

/**
 * Forward declaration of the friend class for IGStreamer interface.
 */
class PadReference;

/**
 * The main class that wraps the Gstreamer API for the Pads.
 *
 * The destruction process is more complicated, not all of the
 * Pads should call gst_object_unref after they are no more needed.
 *
 *
 * For now, there is one scenario, when the pad should be released:
 *  - release the pad, that was obtained through the `get_static_pad` or `get_request_pad` method
 *    after it was moved to be a ghost pad.
 *
 * The ownership of the GstPad pointer is resolved currently by polymorphic behaviour,
 * where the GstreamerPadReference implements IGStreamerPad and provides implementation of
 * method which interacts with GStreamer API, But it does not release the underlying resource (we need
 * that behaviour in some cases).
 *
 * The second class GStreamerPad is providing the same interface, but it also takes care of the
 * GstPad pointer destruction.
 *
 * So, depending on the scenario if native GStreamer API returns a pointer that should be removed.
 * If not please use GStreamerPad, otherwise GStreamerPadReference.
 */
class IPad {
 public:
  virtual ~IPad() = default;

  /**
   * Links the Pad to its source.
   *
   * This follows the GStreamer nomenclature, where the source pad
   * is the one that produces the output. This may not seem strange in this context, but
   * if you look on the GStreamer Element you will often find that source pads are
   * at the back of the Element.
   *                   _________________________     _________________________
   *                  |     Element 1          |    |     Element 2          |
   * --Data Stream--> | Sink Pad |  Source Pad |--->| Sink Pad |  Source Pad |--->
   *                  |________________________|    |________________________|
   *
   * @param src_pad Source Pad that pad will need to connect.
   */
  virtual void link_to_source(const IPad &src_pad) = 0;

  virtual void unlink_from_source(const IPad &src_pad) = 0;

  /**
   * @return The Pad Given name (mostly for debugging)
   */
  [[nodiscard]] virtual std::string get_name() const = 0;

  /**
   * This method only can be accessed by friend classes.
   *
   * @return the raw pointer to the Pad Resource.
   */
  [[nodiscard]] virtual GstPad *get_gst_pad_ptr() const = 0;

  /**
   * Adds the buffer probe callback. The callback will be invoked for every buffer that is flowing through the pad.
   * @param callback_functor
   * @return
   */
  [[nodiscard]] virtual CallbackID add_buffer_probe_callback(std::shared_ptr<IBufferProbeCallbackFunctor> callback_functor) = 0;

  /**
   * Removes the previously added callback using returned ID.
   * @param callback_id
   */
  virtual void remove_buffer_probe_callback(CallbackID callback_id) = 0;

  [[nodiscard]] virtual bool is_video_pad() const = 0;
  [[nodiscard]] virtual bool is_linked() const = 0;
};

/**
 * Pad wrapper for situations where GStreamer does not
 * require (or forbids) releasing the GstPad pointer.
 */
class PadReference : public IPad {
 public:
  explicit PadReference(GstPad *pad_ptr);
  ~PadReference() override = default;

  [[nodiscard]] std::string get_name() const override;
  void link_to_source(const IPad &src_pad) override;
  void unlink_from_source(const IPad& src_pad) override;
  [[nodiscard]] CallbackID add_buffer_probe_callback(std::shared_ptr<IBufferProbeCallbackFunctor> callback_functor) override;
  void remove_buffer_probe_callback(CallbackID callback_id) override;
  bool is_video_pad() const override;
  bool is_linked() const override;
 protected:
  [[nodiscard]] GstPad *get_gst_pad_ptr() const override;

 private:
  GstPad *pad_ptr;
  std::string name;
  BufferProbeCallbackManager buffer_probe_callback_manager;
};

/**
 * Wrapper class for the GstPad structure.
 * This allows for ease of manipulation the underlying pointer with
 * convenient interface.
 */
class Pad : public PadReference {
 public:
  explicit Pad(GstPad *pad_ptr);
  ~Pad() override;
  Pad(const Pad &rhs) = delete;
  Pad(Pad &&rhs) noexcept = delete;
  Pad &operator=(const Pad &rhs) = delete;
  Pad &operator=(Pad &&rhs) noexcept = delete;
};

class PadConstructionError : public PipelineError {
 public:
  using PipelineError::PipelineError;
};

class PadLinkingError : public PipelineError {
 public:
  using PipelineError::PipelineError;
};
}