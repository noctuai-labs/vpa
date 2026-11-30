#pragma once
#include <functional>
#include <memory>
#include <mutex>
#include <queue>

namespace nct {

template<typename T>

class ObjectPool {
 public:
  explicit ObjectPool(std::function<std::unique_ptr<T>()> creator_fn, size_t base_size) :
      creator_fn_(creator_fn) {
    for (int i = 0; i < base_size; i++) {
      refill();
    }
  }

  [[nodiscard]] T *take() {
    std::lock_guard lg(m_);
    if (available_.empty()) {
      refill();
    }

    auto to_return = available_.front();
    available_.pop();
    return to_return;
  }

  void release(T *object) {
    std::lock_guard lg(m_);
    available_.push(object);
  }

 private:
  std::vector<std::unique_ptr<T>> total_objects_;
  std::queue<T *> available_;
  std::function<std::unique_ptr<T>()> creator_fn_;
  std::mutex m_;

  void refill() {
    auto element = creator_fn_();
    available_.push(element.get());
    total_objects_.push_back(std::move(element));
  }
};

}