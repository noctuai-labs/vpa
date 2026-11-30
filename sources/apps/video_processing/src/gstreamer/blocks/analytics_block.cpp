#include "video_processing/gstreamer/blocks/analytics_block.hpp"
#include "video_processing/gstreamer/element_linker.hpp"
#include "video_processing/gstreamer/element_factory.hpp"
#include "video_processing/gstreamer/blocks/common_plugins/queue.hpp"

#include "nct_administration/task_requirements.hpp"

#include <nct_core/log.hpp>

#include <fmt/format.h>
#include <fmt/ostream.h>

namespace nct::gstreamer {

namespace {
constexpr std::string_view LOG_TAG = "AnalyticsBlock";
}

template <typename ModuleT>
std::shared_ptr<ModuleT> try_create_module() {
  try {
    return std::make_shared<ModuleT>();
  } catch (const InvalidFactoryName &err) {
    Log::info(LOG_TAG, fmt::format("Module: {} is not installed. It will be skipped", err.name));
    return nullptr;
  }
}

AnalyticsBlock::AnalyticsBlock(const settings::Processing &processing_settings)
    : processing_settings_(processing_settings) {
  auto required_plugins = TaskRequirements::get_required_plugins(processing_settings.analytics);

  Log::info(LOG_TAG, fmt::format("Initializing plugins: {}, to meet analytic requirements: {}", required_plugins,
                                 processing_settings_.analytics));
  if (required_plugins.contains(AnalyticPlugin::Detector)) {
    detector_plugin_ = try_create_module<DetectorPlugin>();
  }
  if (required_plugins.contains(AnalyticPlugin::Tracker) && processing_settings_.use_tracker) {
    tracker_plugin_ = try_create_module<TrackerPlugin>();
  }
  if (required_plugins.contains(AnalyticPlugin::PoseEstimation)) {
    pose_estimation_plugin_ = try_create_module<PoseEstimationPlugin>();
  }
  if (required_plugins.contains(AnalyticPlugin::ActionClassification)) {
    action_classification_plugin_ = try_create_module<ActionClassificationPlugin>();
  }
  if (required_plugins.contains(AnalyticPlugin::PPE)) {
    ppe_plugin_ = try_create_module<PPEPlugin>();
  }
  if (required_plugins.contains(AnalyticPlugin::FireSmoke)) {
    firesmoke_plugin_ = try_create_module<FiresmokePlugin>();
  }
  if (required_plugins.contains(AnalyticPlugin::FallDetectionCls)) {
    falldetection_plugin_ = try_create_module<FallDetectionPlugin>();
  }
  if (required_plugins.contains(AnalyticPlugin::AppearanceAnomaly)) {
    appearance_anomaly_plugin_ = try_create_module<AppearanceAnomalyPlugin>();
  }
  if (required_plugins.contains(AnalyticPlugin::BedExit)) {
    bed_exit_plugin_ = try_create_module<BedExitPlugin>();
  }
  if (required_plugins.contains(AnalyticPlugin::Wildfire)) {
    wildfire_plugin_ = try_create_module<WildfirePlugin>();
  }
  if (required_plugins.contains(AnalyticPlugin::FlareInspection)) {
    flare_inspection_plugin_ = try_create_module<FlareInspectionPlugin>();
  }
  if (required_plugins.contains(AnalyticPlugin::FireSmokeTunnel)) {
    tunnel_firesmoke_plugin_ = try_create_module<TunnelFiresmokePlugin>();
  }
  if (required_plugins.contains(AnalyticPlugin::IntruderDetection)) {
    intruder_detection_plugin_ = try_create_module<IntruderDetectionPlugin>();
  }

  build();
}

void AnalyticsBlock::build() {
  const QueueLeakyType mode_leaky_type =
      (processing_settings_.input_live ? QueueLeakyType::Downstream : QueueLeakyType::None);
  auto analytic_queue = std::make_shared<Queue>("analytic_queue", 1, mode_leaky_type);
  modules_chain_.emplace_back(analytic_queue);
  SimpleBinElement::add_child_element(*analytic_queue);
  auto internal_queue_idx = 0;
  auto add_module_fn = [this, &internal_queue_idx](const std::shared_ptr<AAnalyticModule> &analytic_module,
                                                   bool needs_queue) {
    constexpr int QUEUE_CAP = 1;
    if (analytic_module) {
      modules_chain_.emplace_back(analytic_module);
      analytic_module->set_use_tracker(processing_settings_.use_tracker);
      SimpleBinElement::add_child_element(*analytic_module);
      if (needs_queue) {
        auto queue = std::make_shared<Queue>(fmt::format("analytic_queue_{}", internal_queue_idx++), QUEUE_CAP,
                                             QueueLeakyType::None);
        modules_chain_.push_back(queue);
        SimpleBinElement::add_child_element(*queue);
      }
    }
  };

  add_module_fn(firesmoke_plugin_, true);
  add_module_fn(detector_plugin_, true);
  add_module_fn(tracker_plugin_, false);
  auto tracker_queue = std::make_shared<Queue>("tracker_queue", 1, mode_leaky_type);
  SimpleBinElement::add_child_element(*tracker_queue);
  modules_chain_.emplace_back(tracker_queue);
  add_module_fn(ppe_plugin_, true);
  add_module_fn(falldetection_plugin_, true);
  add_module_fn(pose_estimation_plugin_, true);
  add_module_fn(action_classification_plugin_, true);
  add_module_fn(appearance_anomaly_plugin_, true);
  add_module_fn(bed_exit_plugin_, true);
  add_module_fn(tunnel_firesmoke_plugin_, true);
  add_module_fn(flare_inspection_plugin_, true);
  add_module_fn(wildfire_plugin_, true);
  add_module_fn(intruder_detection_plugin_, true);

  link_modules();

  auto &first_module = modules_chain_.front();
  auto &last_module = modules_chain_.back();

  sink_pad_ = SimpleBinElement::add_ghost_pad(*first_module->get_sink_pad(), PAD_NAME_DEFAULT_SINK);

  source_pad_ = SimpleBinElement::add_ghost_pad(*last_module->get_source_pad(), PAD_NAME_DEFAULT_SOURCE);

  Log::debug(LOG_TAG, fmt::format("Pipeline has {} analytical modules", modules_chain_.size()));
}

void AnalyticsBlock::link_modules() {
  for (int i = 1; i < modules_chain_.size(); i++) {
    ElementLinker::link(*modules_chain_[i - 1], *modules_chain_[i]);
  }
}

void AnalyticsBlock::update_settings(const settings::AnalyticModules &modules) {
  Log::info(LOG_TAG, "Updating analytical settings of the pipeline");

  if (detector_plugin_) {
    detector_plugin_->set_analytic_settings(modules.detector);
  }
  if (firesmoke_plugin_) {
    firesmoke_plugin_->set_analytic_settings(modules.fire_smoke);
  }
  if (falldetection_plugin_) {
    falldetection_plugin_->set_analytic_settings(modules.fall_detection_cls);
  }
  if (bed_exit_plugin_) {
    bed_exit_plugin_->set_analytic_settings(modules.bed_exit);
  }
  if (ppe_plugin_) {
    ppe_plugin_->set_analytic_settings(modules.ppe);
  }
  if (tunnel_firesmoke_plugin_) {
    tunnel_firesmoke_plugin_->set_analytic_settings(modules.tunnel_fire_smoke);
  }
  if (wildfire_plugin_) {
    wildfire_plugin_->set_analytic_settings(modules.fire_smoke);
  }
  if (flare_inspection_plugin_) {
    flare_inspection_plugin_->set_analytic_settings(modules.flare_inspection);
  }
  if (intruder_detection_plugin_) {
    intruder_detection_plugin_->set_analytic_settings(modules.intruder_detection);
  }
}

std::shared_ptr<IPad> AnalyticsBlock::get_sink_pad() const { return sink_pad_; }

std::shared_ptr<IPad> AnalyticsBlock::get_source_pad() const { return source_pad_; }

}
