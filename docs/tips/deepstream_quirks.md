# Deepstream quirks

## Pipeline does not want to push any frames downstream the nvstreammux

1. Try to set the `VPA_IS_DECLARATIVE_FPS_ENABLED` env value to `no`. This was observed in the Milestone deployment. Any use of FPS filering element was causing the problem of pipeline that does not want to push any batched buffer. This problem was mitigated by disabling the FPS control. We only left `VPA_RTSP_DROP_FRAME_INTERVAL` - which is sensitive to original source framerate. This was no matter if we used our own probe that dropped the buffers from source by timestamp or we used `capsfilter` and `videorate` Gstreamer plugins.

### Possibilities:
Backend already queries the soruce stream using the `ffmpeg` (probably with licensing issues) and they should be able to read the source framerate and we should be able to calculate `DROP_FRAME_INTERVAL` dynamically based on stream real framerate and desired fps.

## Using software decoding

1. You need to install the `/opt/nvidia/deepstream/deepstream/user_additional_install.sh` things to have the video codecs for software decoding installed.
**Note:** Those things may not have valid license for distribution.
2. Set the `VPA_DECODING_COMPUTE` to `cpu`
3. **Note:** For the CPU decoding the `VPA_RTSP_DROP_FRAME_INTERVAL` does not work, its property set to `nvurisrcbin` element and in case of software decoder usage (like `x264` or `x265`) those plugins simply do not have the property to set. The pipeline will be pushing the maximum available framerate.

## Problems with NVTracker

The tracker has its own initial structure that has a queue inside. 