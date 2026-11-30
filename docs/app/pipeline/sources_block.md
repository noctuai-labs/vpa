# Sources Block

![SourcesBlockArchitecture][sources_blocks]

Application on every connected source must create an `universal_src_bin` - this is the block with FPS filter, nvurisrcbin and queue. Those elements are connected directly to a single input (sink_N) on nvstreammuxer element.

The `nvurisrcbin` element should automatically reconnect, but sometimes this mechanism failed on our tests. So in case of any connection lost needed by our components we `reset` the source by removing corresponding `nvurisrcbin` and placing it again to the pipeline. This way we ensure reallocation of required resources.

The queues are leaky in online mode ensuring that only latest frames are taken into the pipeline (this behaviour differs with the Offline mode).

## Why old Nvidia muxer?

**Important:** Source block does use an old version of `nvstreammux`, the new version (at leas on deepstream 6.2 and 6.3) had an issue with stream reconnection. The application was producing a lot of visual artifacts on the stream if any stream was connecting. This is the reason we dropped heterogenus stream resolution and features from new `nvstreammux`. 
We were not experiencing such behaviour on old version of muxer.

The used version is controlled by `USE_NEW_NVSTREAMMUX=no` or `USE_NEW_NVSTREAMMUX=yes`. The default behaviour of the plugin changes, it has different API. So changing only this env value will not work. 

<!-- End of content -->

[sources_blocks]: ../../images/pipeline_sources_block.jpg