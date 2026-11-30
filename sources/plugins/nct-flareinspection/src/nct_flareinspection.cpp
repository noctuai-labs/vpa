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

#include "nct_flareinspection/nct_flareinspection.hpp"
#include "nct_flareinspection/flareinspection_plugin.hpp"
#include "nct_flareinspection/flareinspection_workload.hpp"
#include "nct_flareinspection/settings_adapter.hpp"

using nct::gstreamer::plugin::details;
using nct::gstreamer::plugin::AnalyticPlugin;
using nct::gstreamer::plugin::FlareinspectionPlugin;

/*****************************************************************************
 *
 * Standard Gstreamer boilerplate started
 * Its recommended not to edit this section.
 * The easiest way for the new plugin is to start with bellow section only changing: "noctuai_flareinspection" -> "<new_plugin_name_lowercase>"
 *
 *****************************************************************************/

GST_DEBUG_CATEGORY_STATIC(noctuai_flareinspection_debug);

/* Define our element type. Standard GObject/GStreamer boilerplate stuff */
#define noctuai_flareinspection_parent_class parent_class
G_DEFINE_TYPE(NoctuaiFlareinspection, noctuai_flareinspection, GST_TYPE_BASE_TRANSFORM);

/* Install properties, set sink and src pad capabilities, override the required
 * functions of the base class, These are common to all instances of the
 * element.
 */
/* If you're wondering how bellow method is being referenced - it's because of
 * G_DEFINE_TYPE macro assumes that name of this method will be:
 * <constructed_type_name>_class_init - this macro is called at the top of this
 * file
 */
static void noctuai_flareinspection_class_init(NoctuaiFlareinspectionClass *klass) {
  auto gstelement_class = reinterpret_cast<GstElementClass *>(klass);

  AnalyticPlugin::register_in_system(
      gstelement_class,
      LONG_NAME,
      DESCRIPTION,
      nct::plugin::FlareinspectionSettingsAdapter::get_settings_definition());
}

static void noctuai_flareinspection_init(NoctuaiFlareinspection *noctuai_flareinspection) {
  noctuai_flareinspection->plugin = std::make_unique<FlareinspectionPlugin>();
  auto &firesmoke_plugin = noctuai_flareinspection->plugin;

  firesmoke_plugin->init(GST_BASE_TRANSFORM(noctuai_flareinspection));
}

/**
 * Boiler plate for registering a plugin and an element.
 */
static gboolean noctuai_flareinspection_plugin_init(GstPlugin *plugin) {
  GST_DEBUG_CATEGORY_INIT(noctuai_flareinspection_debug, PLUGIN_NAME, 0, DESCRIPTION);

  return gst_element_register(plugin, PLUGIN_NAME, GST_RANK_PRIMARY,
                              GST_TYPE_NOCTUAI_FLAREINSPECTION);
}

GST_PLUGIN_DEFINE(GST_VERSION_MAJOR, GST_VERSION_MINOR, noctuai_flareinspection,
                  DESCRIPTION, noctuai_flareinspection_plugin_init, PROJECT_VPA_VERSION,
                  details::license.data(), details::binary_package.data(), details::author_url.data())
