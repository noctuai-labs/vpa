# Pipeline Preview

To obtain images of the pipeline (e.g., for debugging purposes), you need to dump the `.dot` file of the pipeline. The example images are displayed below:

## Example Images
Pipeline without any connected stream:
![Example Image 2][pipeline_dump_2]

Pipeline with 2 of 3 streams connected:
![Example Image 1][pipeline_dump_1]

Pipeline with 3 of 3 streams connected:
![Example Image 3][pipeline_dump_3]

Here are the instructions from the [GStreamer documentation][gst_dot_file_link].

## Calling Pipeline Dump from the Application

The `PipelineManager` classes currently have a method called `snapshot` that calls GStreamer functions to generate `.dot` files. However, for it to work, the environment variable `GST_DEBUG_DOT_DIR` must be set. For example, set it to `/tmp/`, and the `.dot` files will be saved there.

To convert the raw `.dot` files, use the following command (ensure that you have `graphviz` installed):

```bash
dot -Tpng -o image.png <path_to_dotfile.dot>
```


[gst_dot_file_link]: https://gstreamer.freedesktop.org/documentation/gstreamer/debugutils.html?gi-language=c
[pipeline_dump_1]: ../images/pipeline_dump_1.png
[pipeline_dump_2]: ../images/pipeline_dump_2.png
[pipeline_dump_3]: ../images/pipeline_dump_3.png