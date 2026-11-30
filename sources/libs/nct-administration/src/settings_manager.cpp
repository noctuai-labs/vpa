#include "nct_administration/settings_manager.hpp"
#include "nct_administration/exceptions.hpp"
#include "logging.hpp"
namespace nct::adm {

using namespace settings;
using ml::DetectorSettings;

bool SettingsManager::is_enabled(const UUID &stream_id, AnalyticTask task) const {
  if (const auto iter = running_tasks_.find(stream_id); iter != running_tasks_.end()) {
    const auto &enabled_tasks = iter->second;
    return enabled_tasks.contains(task);
  } else {
    return false;
  }
}

bool SettingsManager::is_any_enabled(const UUID &stream_id, Analytics tasks) const {
  if (const auto iter = running_tasks_.find(stream_id); iter != running_tasks_.end()) {
    Analytics common_tasks;
    std::set_intersection(tasks.begin(), tasks.end(), iter->second.begin(), iter->second.end(),
                          std::inserter(common_tasks, common_tasks.begin()));
    return !common_tasks.empty();
  } else {
    Log::warn(LOG_TAG, "Stream is not present - assuming it has no analytics.");
    return false;
  }
}

void SettingsManager::set(const UUID &stream_id, const StreamAnalytics &analytics) {
  auto &stream_tasks = running_tasks_[stream_id];
  auto &stream_settings = settings_per_stream[stream_id];

  if (analytics.fire_smoke) {
    Log::info(LOG_TAG, fmt::format("Settings manager: FireSmoke for {}", stream_id));

    stream_tasks.insert(AnalyticTask::FireSmoke);
    modules_.fire_smoke.enable(stream_id, *analytics.fire_smoke);
    stream_settings.fire_smoke = analytics.fire_smoke;
  }

  if (analytics.wildfire) {
    Log::info(LOG_TAG, fmt::format("Settings manager: Wildfire for {}", stream_id));

    stream_tasks.insert(AnalyticTask::Wildfire);
    modules_.wildfire.enable(stream_id, *analytics.wildfire);
    stream_settings.wildfire = analytics.wildfire;
  }

  if (analytics.flareinspection) {
    Log::info(LOG_TAG, fmt::format("Settings manager: FlareInspection for {}", stream_id));

    stream_tasks.insert(AnalyticTask::FlareInspection);
    modules_.flare_inspection.enable(stream_id, *analytics.flareinspection);
    stream_settings.flareinspection = analytics.flareinspection;
  }

  if (analytics.tunnel_fire_smoke) {
    Log::info(LOG_TAG, fmt::format("Settings manager: TunnelFireSmoke for {}", stream_id));

    stream_tasks.insert(AnalyticTask::FireSmokeTunnel);
    modules_.tunnel_fire_smoke.enable(stream_id, *analytics.tunnel_fire_smoke);
    stream_settings.tunnel_fire_smoke = analytics.tunnel_fire_smoke;
  }

  if (analytics.intruderdetection) {
    Log::info(LOG_TAG, fmt::format("Settings manager: IntruderDetection for {}", stream_id));

    stream_tasks.insert(AnalyticTask::IntruderDetection);
    modules_.intruder_detection.enable(stream_id, *analytics.intruderdetection);
    stream_settings.intruderdetection = analytics.intruderdetection;
  }

  if (analytics.fall_detection_cls) {
    Log::info(LOG_TAG, fmt::format("Settings manager: FallDetection for {}", stream_id));

    stream_tasks.insert(AnalyticTask::FallDetection);
    modules_.fall_detection_cls.enable(stream_id, *analytics.fall_detection_cls);
    stream_settings.fall_detection_cls = analytics.fall_detection_cls;
    // enable also the detector module

    DetectorSettings detector_settings;
    detector_settings.detection_threshold = 0.2f;
    detector_settings.detected_classes = {ml::ObjectLabel::PERSON};

    modules_.detector.enable(stream_id, detector_settings);
    stream_settings.detector = detector_settings;
  }

  if (analytics.bed_exit) {
    Log::info(LOG_TAG, fmt::format("Settings manager: BedExit for {}", stream_id));

    stream_tasks.insert(AnalyticTask::BedExit);
    modules_.bed_exit.enable(stream_id, *analytics.bed_exit);

    stream_settings.bed_exit = analytics.bed_exit;
    // enable also the detector module

    DetectorSettings detector_settings;
    detector_settings.detection_threshold = 0.2f;
    detector_settings.detected_classes = {ml::ObjectLabel::PERSON, ml::ObjectLabel::HUMAN_HEAD, ml::ObjectLabel::BED};

    modules_.detector.enable(stream_id, detector_settings);
    stream_settings.detector = detector_settings;
  }

  if (analytics.ppe) {
    Log::info(LOG_TAG, fmt::format("Settings manager: PPE for {}", stream_id));

    stream_tasks.insert(AnalyticTask::PPE);
    modules_.ppe.enable(stream_id, *analytics.ppe);
    stream_settings.ppe = analytics.ppe;
    // enable also the detector module

    DetectorSettings detector_settings;
    detector_settings.detection_threshold = 0.2f;
    detector_settings.detected_classes = {ml::ObjectLabel::PERSON};

    modules_.detector.enable(stream_id, detector_settings);
    stream_settings.detector = detector_settings;
  }
}

void SettingsManager::clear(const UUID &stream_id, AnalyticTask task) {
  Log::debug(LOG_TAG, fmt::format("Clearing task: {} for stream: {}", task, stream_id));
  auto running_tasks_it = running_tasks_.find(stream_id);
  if (running_tasks_it == running_tasks_.end()) {
    Log::error(LOG_TAG, fmt::format("Cannot clear streamID: {}, reason: NOT FOUND", stream_id));
    throw UnknownStreamError(stream_id);
  }

  auto &stream_running_tasks = running_tasks_.at(stream_id);
  if (auto it = stream_running_tasks.find(task); it != stream_running_tasks.end()) {
    stream_running_tasks.erase(it);

    if (stream_running_tasks.empty()) {
      running_tasks_.erase(running_tasks_it);
    }

    disable_task(stream_id, task);
  } else {
    Log::info(LOG_TAG, fmt::format("Stream {} has no {} task enabled", stream_id, task));
    throw AnalyticWasNotEnabled(stream_id, {task});
  }
}

void SettingsManager::disable_task(const UUID &stream_id, AnalyticTask task) {
  Log::info(LOG_TAG, fmt::format("Settings Manager : disabling task: {} for {}", task, stream_id));

  switch (task) {
    case AnalyticTask::FireSmoke: {
      modules_.fire_smoke.disable(stream_id);
      settings_per_stream[stream_id].fire_smoke = std::nullopt;
      break;
    }
    case AnalyticTask::FallDetection: {
      modules_.fall_detection_cls.disable(stream_id);
      settings_per_stream[stream_id].fall_detection_cls = std::nullopt;
      break;
    }
    case AnalyticTask::BedExit: {
      modules_.bed_exit.disable(stream_id);
      settings_per_stream[stream_id].bed_exit = std::nullopt;
      break;
    }
    case AnalyticTask::PPE: {
      modules_.ppe.disable(stream_id);
      settings_per_stream[stream_id].ppe = std::nullopt;
      break;
    }
    case AnalyticTask::Wildfire: {
      modules_.wildfire.disable(stream_id);
      settings_per_stream[stream_id].wildfire = std::nullopt;
      break;
    }
    case AnalyticTask::FireSmokeTunnel: {
      modules_.tunnel_fire_smoke.disable(stream_id);
      settings_per_stream[stream_id].tunnel_fire_smoke = std::nullopt;
      break;
    }
    case AnalyticTask::FlareInspection: {
      modules_.flare_inspection.disable(stream_id);
      settings_per_stream[stream_id].flareinspection = std::nullopt;
      break;
    }
    case AnalyticTask::IntruderDetection: {
      modules_.intruder_detection.disable(stream_id);
      settings_per_stream[stream_id].intruderdetection = std::nullopt;
      break;
    }
    default:
      return;
  }
}

void SettingsManager::clear_all(const UUID &stream_id) {
  running_tasks_.erase(stream_id);

  modules_.fire_smoke.disable(stream_id);
  settings_per_stream[stream_id].fire_smoke = std::nullopt;

  modules_.fall_detection_cls.disable(stream_id);
  settings_per_stream[stream_id].fall_detection_cls = std::nullopt;

  modules_.bed_exit.disable(stream_id);
  settings_per_stream[stream_id].bed_exit = std::nullopt;

  modules_.ppe.disable(stream_id);
  settings_per_stream[stream_id].ppe = std::nullopt;

  modules_.wildfire.disable(stream_id);
  settings_per_stream[stream_id].wildfire = std::nullopt;

  modules_.tunnel_fire_smoke.disable(stream_id);
  settings_per_stream[stream_id].tunnel_fire_smoke = std::nullopt;

  modules_.flare_inspection.disable(stream_id);
  settings_per_stream[stream_id].flareinspection = std::nullopt;

  modules_.intruder_detection.disable(stream_id);
  settings_per_stream[stream_id].intruderdetection = std::nullopt;
}

Analytics SettingsManager::get_not_supported_requested_analytics(const StreamAnalytics &stream_analytics) const {
  Analytics not_supported_analytics;
  const auto requested_analytics = stream_analytics.get_analytics();

  std::set_difference(requested_analytics.begin(), requested_analytics.end(), app_enabled_analytics_.begin(),
                      app_enabled_analytics_.end(),
                      std::inserter(not_supported_analytics, not_supported_analytics.end()));

  return not_supported_analytics;
}

}