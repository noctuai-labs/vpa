#pragma once

#include "nct_core/meta/frame_meta.hpp"

#include <nvdsmeta.h>
#include <gstnvdsmeta.h>
#include <glib.h>

namespace nct::ml::meta {

template <typename T>
class NVDSCustomMetaHelper {
 public:
  static gpointer create(const T& properties) { return new T(properties); }

  static gpointer copy_fn(gpointer data, gpointer) {
    auto nvds_user_meta = static_cast<NvDsUserMeta*>(data);
    auto properties = static_cast<T*>(nvds_user_meta->user_meta_data);

    return new T(*properties);
  }

  static void release_fn(gpointer data, gpointer) {
    auto nvds_user_meta = static_cast<NvDsUserMeta*>(data);
    auto properties = static_cast<T*>(nvds_user_meta->user_meta_data);

    delete properties;
    nvds_user_meta->user_meta_data = nullptr;
  }
};

}