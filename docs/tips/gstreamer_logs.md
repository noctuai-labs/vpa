# GStreamer logs

## Logging from Gstreamer

Just set the `GST_DEBUG` env value to:
1-error
2-warn  // this will produce a huge wall of logs due to timestamps in rtsp streams.
3-info
4-debug
5-trace


## Logging from Deepstream components:

Sometimes they have a identifier that allow to identify the component which produced such log message. Sometimes they are cryptic as:

```log
Error: push(-33)
```

