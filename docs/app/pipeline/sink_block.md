# Sink Block

## Architecture

The sink block is fairy straightforward:
![Sink block][sink_block]


The sink may be a simple `fakesink` or `noctuai_jpeg_sink` element with `fakesink` after it. Its important that before sink there is a dropping queue, if jpeg encoding and saving frames is too time consuming this will be first place to reduce framerate, not the analytic processing part.

<!-- End of content -->
[sink_block]: ../../images/pipeline_sinks.jpg
