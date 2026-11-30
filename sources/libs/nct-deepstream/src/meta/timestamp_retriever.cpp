#include "nct_deepstream/meta/timestamp_retriever.hpp"
#include "../logging.hpp"
#include <nct_administration/context.hpp>
#include <nct_core/log.hpp>

#include <string>

namespace nct::deepstream {

namespace {
constexpr unsigned long ns_to_ms_divider{1000000};
}
datetime::Timestamp TimestampRetriever::read(const NvDsFrameMeta& frame_meta) {
  if (adm::Context::get_instance().app_mode_provider.get_app_mode() == adm::AppMode::OFFLINE) {
    if (GST_CLOCK_TIME_NONE == frame_meta.buf_pts) {
      const std::string pts_none_message{
          "Frame PTS is undefined (GST_CLOCK_TIME_NONE), cannot calculate frame timestamp in VPA OFFLINE mode"};
      Log::debug(LOG_TAG, pts_none_message);
      throw NoctuaiError(pts_none_message);
    }
    // in offline mode we return time elapsed since the beginning of Unix epoch
    return datetime::from_unix_timestamp_ms(frame_meta.buf_pts / ns_to_ms_divider);
  }

  else {
    const auto& ntp_timestamp = frame_meta.ntp_timestamp;

    if (ntp_timestamp == 0) {
      return datetime::now();
    }

    return datetime::from_unix_timestamp_ms(ntp_timestamp / ns_to_ms_divider);
  }
}
}