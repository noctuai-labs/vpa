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

#include "nct_gstreamer/gstreamer.hpp"

/* Package and library details required for plugin_init */
#define PACKAGE "noctuai"
#define PLUGIN_NAME "noctuai_motion_anomalty"
#define LONG_NAME "Object motion anomaly plugin"
#define DESCRIPTION "Noctuai plugin to perform motion anomaly analysis"

G_BEGIN_DECLS
/* Standard boilerplate stuff */
typedef struct _NoctuaiMotionAnomaly NoctuaiMotionAnomaly;
typedef struct _NoctuaiMotionAnomalyClass NoctuaiMotionAnomalyClass;

/* Standard boilerplate stuff */
#define GST_TYPE_NOCTUAI_MOTION_ANOMALY (noctuai_motion_anomaly_get_type())
#define noctuai_motion_anomaly(obj)                                                  \
  (G_TYPE_CHECK_INSTANCE_CAST((obj), GST_TYPE_NOCTUAI_MOTION_ANOMALY,                \
                              NoctuaiMotionAnomaly))
#define NOCTUAI_MOTION_ANOMALY_CLASS(klass)                                          \
  (G_TYPE_CHECK_CLASS_CAST((klass), GST_TYPE_NOCTUAI_MOTION_ANOMALY,                 \
                           NoctuaiMotionAnomalyClass))
#define NOCTUAI_MOTION_ANOMALY_GET_CLASS(obj)                                        \
  (G_TYPE_INSTANCE_GET_CLASS((obj), GST_TYPE_NOCTUAI_MOTION_ANOMALY,                 \
                             NoctuaiMotionAnomalyClass))
#define GST_IS_NOCTUAI_MOTION_ANOMALY(obj)                                           \
  (G_TYPE_CHECK_INSTANCE_TYPE((obj), GST_TYPE_NOCTUAI_MOTION_ANOMALY))
#define GST_IS_NOCTUAI_MOTION_ANOMALY_CLASS(klass)                                   \
  (G_TYPE_CHECK_CLASS_TYPE((klass), GST_TYPE_NOCTUAI_MOTION_ANOMALY))
#define NOCTUAI_MOTION_ANOMALY_CAST(obj) ((NoctuaiMotionAnomaly *)(obj))

// Using the empty struct here in order to get the GStreamer macros working
struct _NoctuaiMotionAnomaly : public nct::gstreamer::plugin::GstWrapper {

};

// Boiler plate stuff
struct _NoctuaiMotionAnomalyClass {
  GstBaseTransformClass parent_class;
};

GType noctuai_motion_anomaly_get_type(void);

G_END_DECLS
