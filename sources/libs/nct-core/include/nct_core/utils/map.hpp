#pragma once
#include <map>
#include <unordered_map>

namespace nct {

template<class MAP>
auto& get_or_insert_default(MAP &map, const typename MAP::key_type &key, const typename MAP::mapped_type& default_value) {
  auto iterator = map.find(key);

  if (iterator == map.end()) {
    auto [inserted_el_iterator, was_created] = map.emplace(std::make_pair(key, default_value));
    iterator = inserted_el_iterator;
  }

  return iterator->second;
}

}