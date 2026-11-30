#pragma once

#include "video_processing/gstreamer/element.hpp"
#include "video_processing/gstreamer/bin.hpp"
#include "video_processing/gstreamer/blocks/common_plugins/queue.hpp"
#include "components/analytical_module.hpp"

#include <nct_settings/analytics.hpp>
#include <nct_settings/processing.hpp>
#include <nct_administration/app_mode_provider.hpp>

#include <functional>

#include "components/analytics/detector_plugin.hpp"
#include "components/analytics/tracker_plugin.hpp"
#include "components/analytics/firesmoke_plugin.hpp"
#include "components/analytics/falldetection_plugin.hpp"
#include "components/analytics/action_classification_plugin.hpp"
#include "components/analytics/pose_estimation_plugin.hpp"
#include "components/analytics/ppe_plugin.hpp"
#include "components/analytics/appearance_anomaly_plugin.hpp"
#include "components/analytics/bed_exit_plugin.hpp"
#include "components/analytics/wildfire_plugin.hpp"
#include "components/analytics/tunnel_firesmoke_plugin.hpp"
#include "components/analytics/flareinspection_plugin.hpp"
#include "components/analytics/intruderdetection_plugin.hpp"

namespace nct::gstreamer {

class AnalyticsBlock : public SimpleBinElement, public IConsumerElement, public IProducerElement {
 public:
  explicit AnalyticsBlock(const settings::Processing &processing_settings);

  [[nodiscard]] std::shared_ptr<IPad> get_sink_pad() const override;
  [[nodiscard]] std::shared_ptr<IPad> get_source_pad() const override;
  void update_settings(const settings::AnalyticModules &modules);

 private:
  const settings::Processing processing_settings_;
  std::shared_ptr<DetectorPlugin> detector_plugin_;
  std::shared_ptr<TrackerPlugin> tracker_plugin_;
  std::shared_ptr<FiresmokePlugin> firesmoke_plugin_;
  std::shared_ptr<FallDetectionPlugin> falldetection_plugin_;
  std::shared_ptr<ActionClassificationPlugin> action_classification_plugin_;
  std::shared_ptr<PoseEstimationPlugin> pose_estimation_plugin_;
  std::shared_ptr<PPEPlugin> ppe_plugin_;
  std::shared_ptr<AppearanceAnomalyPlugin> appearance_anomaly_plugin_;
  std::shared_ptr<BedExitPlugin> bed_exit_plugin_;
  std::shared_ptr<WildfirePlugin> wildfire_plugin_;
  std::shared_ptr<TunnelFiresmokePlugin> tunnel_firesmoke_plugin_;
  std::shared_ptr<FlareInspectionPlugin> flare_inspection_plugin_;
  std::shared_ptr<IntruderDetectionPlugin> intruder_detection_plugin_;

  std::vector<std::shared_ptr<SimpleSISOElement>> modules_chain_;

  std::shared_ptr<IPad> sink_pad_;
  std::shared_ptr<IPad> source_pad_;

  void build();
  void link_modules();
};

}