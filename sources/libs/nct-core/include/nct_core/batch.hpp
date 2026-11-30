#pragma once
#include "nct_core/camera_info.hpp"
#include "nct_core/exceptions.hpp"

#include <unordered_map>
#include <vector>
#include <nct_core/log.hpp>

namespace nct {

/**
 * Alias for batched result class
 */
template <class T>
using Batch = std::unordered_map<StreamID, T>;

template <class T>
Batch<T> compose_batch(std::vector<T> &&values, const std::vector<StreamID> &stream_order) {
  auto index = 0;
  if (values.size() != stream_order.size()) {
    throw InvalidArgument("Batch resolver requires results and stream order vectors to be the same length.");
  }

  Batch<T> batched_result = {};
  for (const auto &stream_id : stream_order) {
    if (batched_result.find(stream_id) != batched_result.end()) {
      Log::warn("Batch", "The resutls in batch will be overriden");
    }

    batched_result.insert(std::make_pair(stream_id, std::move(values[index++])));
  }

  return batched_result;
}

template <class T>
Batch<T> compose_batch(std::vector<T> &values, const std::vector<StreamID> &stream_order) {
  auto index = 0;
  if (values.size() != stream_order.size()) {
    throw InvalidArgument("Batch resolver requires results and stream order vectors to be the same length.");
  }

  Batch<T> batched_result = {};
  for (const auto &stream_id : stream_order) {
    if (batched_result.find(stream_id) != batched_result.end()) {
      Log::warn("Batch", "The resutls in batch will be overriden");
    }

    batched_result.insert(std::make_pair(stream_id, values[index++]));
  }

  return batched_result;
}

}