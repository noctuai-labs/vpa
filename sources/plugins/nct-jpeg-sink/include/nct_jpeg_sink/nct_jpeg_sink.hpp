/**
 * Copyright (c) 2017-2020, NVIDIA CORPORATION.  All rights reserved.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a
 * copy of this software and associated documentation files (the "Software"),
 * to deal in the Software without restriction, including without limitation
 * the rights to use, copy, modify, merge, publish, distribute, sublicense,
 * and/or sell copies of the Software, and to permit persons to whom the
 * Software is furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
 * THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
 * DEALINGS IN THE SOFTWARE.
 */

#pragma once

#include <nct_gstreamer/gstreamer.hpp>

/* Package and library details required for plugin_init */
#define PACKAGE "noctuai"
#define PLUGIN_NAME "noctuai_jpeg_sink"
#define LONG_NAME "Noctuai jpeg sink plugin"
#define DESCRIPTION "Noctuai plugin to perform dumping of the frames with the related metadata"

G_BEGIN_DECLS
/* Standard boilerplate stuff */
typedef struct _NoctuaiJpegSink NoctuaiJpegSink;
typedef struct _NoctuaiJpegSinkClass NoctuaiJpegSinkClass;

/* Standard boilerplate stuff */
#define GST_TYPE_NOCTUAI_JPEG_SINK (noctuai_jpeg_sink_get_type())
#define noctuai_jpeg_sink(obj)                                                  \
  (G_TYPE_CHECK_INSTANCE_CAST((obj), GST_TYPE_NOCTUAI_JPEG_SINK,                \
                              NoctuaiJpegSink))
#define NOCTUAI_JPEG_SINK_CLASS(klass)                                          \
  (G_TYPE_CHECK_CLASS_CAST((klass), GST_TYPE_NOCTUAI_JPEG_SINK,                 \
                           NoctuaiJpegSinkClass))
#define NOCTUAI_JPEG_SINK_GET_CLASS(obj)                                        \
  (G_TYPE_INSTANCE_GET_CLASS((obj), GST_TYPE_NOCTUAI_JPEG_SINK,                 \
                             NoctuaiJpegSinkClass))
#define GST_IS_NOCTUAI_JPEG_SINK(obj)                                           \
  (G_TYPE_CHECK_INSTANCE_TYPE((obj), GST_TYPE_NOCTUAI_JPEG_SINK))
#define GST_IS_NOCTUAI_JPEG_SINK_CLASS(klass)                                   \
  (G_TYPE_CHECK_CLASS_TYPE((klass), GST_TYPE_NOCTUAI_JPEG_SINK))
#define NOCTUAI_JPEG_SINK_CAST(obj) ((NoctuaiJpegSink *)(obj))

// Using the empty struct here in order to get the GStreamer macros working
struct _NoctuaiJpegSink : public nct::gstreamer::plugin::GstWrapper {

};

// Boiler plate stuff
struct _NoctuaiJpegSinkClass {
  GstBaseTransformClass parent_class;
};

GType noctuai_jpeg_sink_get_type(void);

G_END_DECLS
