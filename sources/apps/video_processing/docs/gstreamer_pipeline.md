# Gstreamer Pipeline

The Gstreamer documentation can be found
here [Gstreamer Application Development Manual](https://gstreamer.freedesktop.org/documentation/application-development/index.html?gi-language=c)

The `GstPipeline` class implements the `IPipeline` interface. The pipeline is the main analytic component of the system.

The `GstPipeline` consists of something that was called a `Block`. The `Block` is an functional element of the pipeline.

---
**IMPORTANT NOTE**

Please note, that depending on the platform pipeline may require different configuration. For instance, on Jetson
platform after using the `nvosd` (Nvidia's metadata drawer) element pipeline must use `nvvidconvert` element to convert
the buffer back to the NVMM memory
(This step is not required when the application is running on the dGPU).

---

The `GstPipeline` consists of the following blocks (in order of presence in the pipeline).

1. [SourceBlock](source_block.md)
2. [StreamMuxerBlock](stream_muxer_block.md)
3. [AnalyticsBlock](analytics_block.md)
4. [OSDBlock](osd_block.md) // TODO: Check if OSDBlock should be preceded by the ConverterBlock
5. [ConverterBlock](converter_block.md)
6. [SinkBlock](sink_block.md)

And the flow between elemnets may be shown as here:
![Pipeline structure](resources/pipeline_structure.png)

## Naming conventions

- **Element**

In GStreamer API there is a `GstElement` type, which is a very wide term. This is the main type for everything that can
be put into pipeline. This means the single elements that are listed under the `gst-inspect-1.0`
or more complex entities that consists of several elements that were put inside the `GstBin` container.

- **GstreamerBin**

This the element that groups several elements together. The important thing to notice here is the fact, that **
GstreamerBin** must mimic the sink and source pads of its edge elements.

- **Block**

This is the concept introduced for the **Video Processing** application pipeline. Because the application is meant to be
used in video processing, the pipeline can be divided into functional parts, where the flow of data between should not
be changed. The **Block** also manages the settings for each component.

- **Pipeline**

Just simply the blocks connected together.

## Quick summary of the Gstreamer API

This section is only a **surface description** of the GStreamer API that is used.

For more info, please refer to:

- [Application Development Manual](https://gstreamer.freedesktop.org/documentation/application-development/index.html?gi-language=c)
- [gst-inspect-1.0](https://gstreamer.freedesktop.org/documentation/tools/gst-inspect.html?gi-language=c) - very useful
  to find out what the specific component can do. It also gives information about the additional plugins that are
  available on target development platform.
- [gst-launch-1.0](https://gstreamer.freedesktop.org/documentation/tools/gst-launch.html?gi-language=c) - the tool used
  to test the pipeline via the command line (unfortunately the full pipeline must be written in CLI syntax, which may
  lead to very long commands, but its a great way to quickly test any element).

### Creating the element

The elements (except of `GstBin`) are created using the element factories. The gstreamer function to do this is called
[`gst_element_factory_create`](https://gstreamer.freedesktop.org/documentation/gstreamer/gstelementfactory.html?gi-language=c#gst_element_factory_make)
It returns a raw pointer to the `GstElement` data type. Note, that the resource must be released via
the `gst_object_unref` function.

The memory management is handled by the template implementation of the `GstreamerElement` - which automatically clears
the underlying resource after exiting the scope. Its highly recommended to use `GstreamerElementFactory::create()`
method which accepts the **gstreamer factory name** string.

There are corresponding wrapper classes to the `GstreamerBin` which also should be created using those objects.

### Adding the elements to the pipeline

In order to get the element working, it must be added to the pipeline (or its ancestor element - but the same rule
applies).

To do so, you can add the `GstreamerElement` to the `GstreamerBin` (Note: its also allowed to add bin to another bin,
since `GstreamerBin` is also a `GstreamerElement`).

To do so, please call the `add_element()` method od `GstreamerBin` class.

### Linking the elements together

For linking the `ElementLinker` class with static helper methods was provided. It works with instances that
implements `IVideoProducer` and `IVideoConsumer` interfaces.

Note, that linking of the `*Block` elements has been already done in implementation of the `GstreamerPipeline` class. 
