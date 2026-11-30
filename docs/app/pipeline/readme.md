# Pipeline 

- [Sources][pipeline_sources]
- [Analytics][pipeline_analytics]
- [Sinks][pipeline_sinks]

## Pipeline structure

The main pipeline structue can be shown as here: 

![structure][pipeline_structure]

- **Sources Block** - a functional component where connection to all selected sources takes place and muxing them into batches. The output of this block **MUST** have batches and all the deepstream metadata structures must be created. This is achieved by the presence of `nvstreammux` essential Deepstream component.
- **Analytics Block** - a functional component where all the analytics take place. All of the plugins must modify related metadata for each frame if processing for them is enabled.
- **Sink Block** - the last component, this may include different configurations of the pipeline, but is necessary. Pipeline must have a sink (can be `fakesink`, but there must be a place where all the buffers will be discarded.)

**Probes**

- **Buffer Timestamp Probe** - the probe to only add the start processing timestamp on each buffer taken into the processing. Its needed for measuring the total buffer latency.
- **Result probe** - the probe that reads all filled metadata after finished processing of the batched frames. This probe can have multiple functions called, in the app:
  - telemetry publish - publishes telemetry results on the AppBroker.
  - read total processing latency - publishes performance message for total latency message on the AppBroker.
  - Stream alive probe - This probe ticks all the streams from which frames were present in the current batch. Its essential to keep aware of alive streams. **Application reads the stream alive frames at the end to ensure the **

<!-- End of content -->
[pipeline_sinks]: ./sink_block.md
[pipeline_sources]: ./sources_block.md
[pipeline_analytics]: ./analytic_block.md
[pipeline_structure]: ../../images/pipeline_simplified.jpg

## License

Project code is available under [AGPL-3.0-only](../../../LICENSE). A separate Enterprise license is available for proprietary use of our code.
