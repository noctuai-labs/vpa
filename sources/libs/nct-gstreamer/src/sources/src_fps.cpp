#include "nct_gstreamer/sources/src_fps.hpp"
#include "../logging.hpp"

namespace nct::gstreamer {

StreamFPSFilter::StreamFPSFilter(const float target_fps) {
  float period_ms = 1000.f / target_fps;

  frame_min_interval_ns_ = period_ms * 1000000ULL;

  Log::debug(LOG_TAG, fmt::format("Creating FPS filter, target fps: {}, frame period: {} ns", target_fps,
                                  frame_min_interval_ns_));
}

void StreamFPSFilter::set_next_pts_from_current(const GstClockTime& current_pts) {
  next_pts_ = current_pts + frame_min_interval_ns_;
}

bool StreamFPSFilter::should_pass_pts(const GstClockTime& current_pts) const { return current_pts > next_pts_; }

}