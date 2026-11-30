#include "nct_jpeg_sink/jpeg_sink_plugin.hpp"
#include "nct_jpeg_sink/jpeg_sink_workload.hpp"
#include "nct_deepstream/batch_buffer.hpp"
#include <nct_plugin_common/synchronous_workload_runner.hpp>

namespace nct::gstreamer::plugin {

JpegSinkPlugin::JpegSinkPlugin() : AnalyticPlugin(nct::AnalyticPlugin::JpegDump) {}

void JpegSinkPlugin::initialize() {
  workload = std::make_shared<ml::JpegSinkWorkload>();

  workload_runner = std::make_unique<SynchronousWorkloadRunner>(workload, std::make_unique<DeepstreamBufferFactory>());
}

}