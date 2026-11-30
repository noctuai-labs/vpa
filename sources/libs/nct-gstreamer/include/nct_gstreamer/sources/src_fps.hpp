#pragma once
#include <gst/gst.h>

namespace nct::gstreamer {

class StreamFPSFilter {
 public:
  explicit StreamFPSFilter(const float target_fps);

  void set_next_pts_from_current(const GstClockTime& current_pts);
  bool should_pass_pts(const GstClockTime& current_pts) const;

 private:
  GstClockTime next_pts_{0};
  GstClockTime frame_min_interval_ns_;
};

}