# Gstreamer Commands

Bellow are listed useful gstreamer pipelines that can be run from command line for quick evaluation
(without need to run pipeline through the application). Those may be handy during debugging.

## Debugging steps:
1. In command line run `gdb gst-inspect-1.0`
2. Set the breakpoints (in gdb you have to do it by hand using `b <source_file>:line_no`) 
3. In gdb run `r <pipeline content after the gst-inspect-1.0 (it means args)>`
4. Tip: Because the gdb command line is pretty heavy in terms of commands that are required
   (and they aren't cached between sessions) you can try to add some startup scripts if you 
   would need to spend with it some time
   
### Sample pipeline:

Running the pipeline on file input with output to file:
```bash
gst-launch-1.0 \
 filesrc location=/workspace/videos/input.mp4 ! \
 qtdemux ! \
 h264parse ! \
 nvv4l2decoder ! \
 m.sink_0 nvstreammux name=m width=1920 height=1080 batch-size=1 ! \
 queue leaky=downstream ! \
 noctuai_detector ! \
 nvtracker tracker-width=1920 tracker-height=1080 ll-lib-file=/opt/nvidia/deepstream/deepstream-5.0/lib/libnvds_mot_iou.so ! \
 noctuai_attributes ! \
 noctuai_pose_estimation ! \
 queue leaky=downstream ! \
 noctuai_action_classification ! \
 noctuai_osd ! \
 queue leaky=downstream ! \
 nvvideoconvert ! \
 nvdsosd ! \
 nvvideoconvert ! \
 nvv4l2h264enc ! h264parse ! \
 filesink location=output.mp4
```

Running the pipeline with file input and screen output:

```bash
gst-launch-1.0 \
 filesrc location= /workspace/videos/input.mp4 ! \
 qtdemux ! \
 h264parse ! \
 nvv4l2decoder ! \
 m.sink_0 nvstreammux name=m width=1920 height=1080 batch-size=1 ! \
 noctuai_detector ! \
 nvtracker tracker-width=1920 tracker-height=1080 ll-lib-file=/opt/nvidia/deepstream/deepstream-5.0/lib/libnvds_mot_iou.so ! \
 noctuai_attributes ! \
 noctuai_pose_estimation ! \
 noctuai_action_classification ! \
 noctuai_firesmoke ! \
 nvvideoconvert ! \
 noctuai_osd ! \
 nvdsosd ! \
 nvvideoconvert ! \
 nveglglessink
```