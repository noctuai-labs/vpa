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
#define PLUGIN_NAME "noctuai_tunnel_firesmoke"
#define LONG_NAME "Firesmoke detection plugin in tunnels"
#define DESCRIPTION "Noctuai plugin to perform fire & smoke detection task in tunnels"

G_BEGIN_DECLS
/* Standard boilerplate stuff */
typedef struct _NoctuaiTunnelFiresmoke NoctuaiTunnelFiresmoke;
typedef struct _NoctuaiTunnelFiresmokeClass NoctuaiTunnelFiresmokeClass;

/* Standard boilerplate stuff */
#define GST_TYPE_NOCTUAI_TUNNEL_FIRESMOKE (noctuai_tunnel_firesmoke_get_type())
#define noctuai_tunnel_firesmoke(obj)                                                  \
  (G_TYPE_CHECK_INSTANCE_CAST((obj), GST_TYPE_NOCTUAI_TUNNEL_FIRESMOKE,                \
                              NoctuaiTunnelFiresmoke))
#define NOCTUAI_FIRESMOKE_CLASS(klass)                                          \
  (G_TYPE_CHECK_CLASS_CAST((klass), GST_TYPE_NOCTUAI_TUNNEL_FIRESMOKE,                 \
                           NoctuaiTunnelFiresmokeClass))
#define NOCTUAI_FIRESMOKE_GET_CLASS(obj)                                        \
  (G_TYPE_INSTANCE_GET_CLASS((obj), GST_TYPE_NOCTUAI_TUNNEL_FIRESMOKE,                 \
                             NoctuaiTunnelFiresmokeClass))
#define GST_IS_NOCTUAI_FIRESMOKE(obj)                                           \
  (G_TYPE_CHECK_INSTANCE_TYPE((obj), GST_TYPE_NOCTUAI_TUNNEL_FIRESMOKE))
#define GST_IS_NOCTUAI_FIRESMOKE_CLASS(klass)                                   \
  (G_TYPE_CHECK_CLASS_TYPE((klass), GST_TYPE_NOCTUAI_TUNNEL_FIRESMOKE))
#define NOCTUAI_FIRESMOKE_CAST(obj) ((NoctuaiTunnelFiresmoke *)(obj))

// Using the empty struct here in order to get the GStreamer macros working
struct _NoctuaiTunnelFiresmoke : public nct::gstreamer::plugin::GstWrapper {

};

// Boiler plate stuff
struct _NoctuaiTunnelFiresmokeClass {
  GstBaseTransformClass parent_class;
};

GType noctuai_tunnel_firesmoke_get_type(void);

G_END_DECLS
