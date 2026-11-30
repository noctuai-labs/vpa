#pragma once
#include <memory>
#include <string>
#include "video_processing/gstreamer/element.hpp"
#include "video_processing/gstreamer/bin.hpp"

namespace nct::gstreamer {

class SimpleElement : public virtual IElement {
 public:
  explicit SimpleElement(const std::string_view &factory_name, const std::string &element_name = "");
  explicit SimpleElement(std::unique_ptr<IElement> &&element_ptr);
  ~SimpleElement() override = default;
  [[nodiscard]] std::shared_ptr<IPad> get_static_pad(const std::string &pad_name) const override;
  [[nodiscard]] std::shared_ptr<IPad> get_request_pad(const std::string &pad_name) const override;
  [[nodiscard]] std::string get_name() const override;
  [[nodiscard]] GstElement *get_gst_element_ptr() const override;

  void on_pad_added_callback(std::function<void(IElement &, IPad &)> on_pad_added) override;
  void set_property(const std::string_view &property_name, const std::string &value) override;
  void set_property(const std::string_view &property_name, bool value) override;
  void set_property(const std::string_view &property_name, int value) override;
  void set_property(const std::string_view &property_name, float value) override;
  void disable_callbacks() override;

  void start() override;
  void stop() override;
  [[nodiscard]] CallbackID add_pad_added_callback(std::shared_ptr<IPadAddedCallbackFunctor> pad_added_callback_functor) override;
  void remove_pad_added_callback(CallbackID callback_id) override;
  void on_added_to_pipeline(Pipeline &pipeline) override;
 protected:
  std::unique_ptr<IElement> element_ptr;
};

class SimpleBinElement : public SimpleElement,
                         public virtual IBinElement {
 public:
  explicit SimpleBinElement(const std::string &name = "");
  explicit SimpleBinElement(std::unique_ptr<IElement> &&element_ptr);
  ~SimpleBinElement() override = default;

  void add_child_element(IElement &child_element) override;
  void remove_child_element(IElement &child_element) override;

  [[nodiscard]] std::unique_ptr<IPad> add_ghost_pad(IPad &pad_to_publish, const std::string &name) override;
  void on_added_to_pipeline(Pipeline &pipeline) override;
 private:
  std::vector<std::reference_wrapper<IElement>> children;
  Pipeline *parent_pipeline = nullptr;
};

class PipelineBin : public SimpleBinElement {
 public:
  explicit PipelineBin(Pipeline *pipeline, const std::string &name = "");
  void add_child_element(IElement &child_element) override;
 private:
  Pipeline *pipeline;
};

/**
 * An simple class that represents the simple element (a standalone one), not a bin
 * that has only:
 *      FACTORY_NAME,
 *      SINGLE SOURCE PAD,
 *      SINGLE OUTPUT PAD
 *      Properties
 *
 * SISO stands for "Single Input Single Output"
 * in GStreamer nomenclature the "SSSS" ("Single Sink Single Source") would be more suitable,
 * but it looks weird.
 */
class SimpleSISOElement : public SimpleElement,
                          public virtual IFilterElement {
 public:
  explicit SimpleSISOElement(const std::string_view &factory_name, const std::string &name = "");

  [[nodiscard]] std::shared_ptr<IPad> get_source_pad() const override;
  [[nodiscard]] std::shared_ptr<IPad> get_sink_pad() const override;
 private:
  std::shared_ptr<IPad> source_pad;
  std::shared_ptr<IPad> sink_pad;
};

}