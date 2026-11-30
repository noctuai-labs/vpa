#pragma once
#include <nct_core/time.hpp>
#include <type_traits>
#include <nct_core/ml/common/detected_object.hpp>

namespace nct::ml {

template <typename T1, typename T2>
class IProcessor {
 public:
  virtual ~IProcessor() = default;
  virtual void update(const T1 &val, const datetime::Timestamp &timestamp) = 0;
  [[nodiscard]] virtual const T2 &value() const = 0;
};

template <typename ProcessorT, typename T1, typename T2>
class TemporalState {
  static_assert(std::is_base_of_v<IProcessor<T1, T2>, ProcessorT>);

  struct ProcessedItem {
    ProcessorT processor;
    datetime::Timestamp last_seen;
  };

 public:
  explicit TemporalState(const datetime::Seconds &timeout) : timeout(timeout){};

  void clear_stale(const datetime::Timestamp &timestamp) {
    auto stale_ids = std::vector<ObjectID>();
    for (auto &[object_id, item] : processors) {
      auto time_difference = timestamp - item.last_seen;
      if (time_difference > timeout) {
        stale_ids.emplace_back(object_id);
      }
    }

    for (auto id_to_remove : stale_ids) {
      processors.erase(id_to_remove);
    }
  };

  void update(const ObjectID &object_id, const T1 &value, const datetime::Timestamp timestamp) {
    if (processors.find(object_id) == processors.end()) {
      auto processor = ProcessorT();
      auto new_item = ProcessedItem{processor, timestamp};
      processors.emplace(std::make_pair(object_id, new_item));

    } else {
      auto &processed_item = processors.at(object_id);
      processed_item.processor.update(value, timestamp);
      processed_item.last_seen = timestamp;
    }
  }

  const T2 &at(const ObjectID &object_id) { return processors.at(object_id).processor.value(); };

 private:
  datetime::Seconds timeout;
  std::unordered_map<ObjectID, ProcessedItem> processors;
};

}