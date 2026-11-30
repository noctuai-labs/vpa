#pragma once
#include <type_traits>
#include "nct_core/exceptions.hpp"
#include "nct_core/time.hpp"

namespace nct::ml {

template<class T>
class IScoreFilter {
 public:
  virtual ~IScoreFilter() = default;

  virtual void add_sample(const T &sample) = 0;

  [[nodiscard]] virtual const T &get_value() const = 0;
};

template<typename T>
class ExponentialFilter : public IScoreFilter<T> {
  static_assert(std::is_floating_point<T>::value, "T must be an floating point type");

 public:
  explicit ExponentialFilter(T current_val_weight, T value = 0)
      : current_val_weight_(current_val_weight), value_(value) {
    if (current_val_weight >= one_ || current_val_weight < 0) {
      throw InvalidArgument("Filter weight might only be in [0,1] range.");
    }

    new_sample_weight_ = (one_ - current_val_weight_);
  }

  void add_sample(const T &sample) override {
    value_ = sample * new_sample_weight_ + value_ * current_val_weight_;
  }

  [[nodiscard]] const T &get_value() const override {
    return value_;
  }

 private:
  static constexpr T one_ = static_cast<T>(1);
  T new_sample_weight_;
  T current_val_weight_;
  T value_;
};

struct MaxChangeRateFilterSettings {
  datetime::Milliseconds period;
};

// Max rate of change is given by the settings.
// It defines the minimum time period for smoothed signal to go from min to max range.
class MaxChangeRateFilter {
 public:
  explicit MaxChangeRateFilter(const MaxChangeRateFilterSettings settings,
                               float value = 0,
                               datetime::Timestamp now = datetime::now()) :
      settings_(settings), last_sample_timestamp_(now), value_(value) {

  }

  void add_sample(float sample, const datetime::Timestamp& now = datetime::now()) {
    if (now < last_sample_timestamp_) {
      value_ = sample;
    } else {
      auto sample_period_fraction = calc_period_fraction(now);
      value_ = value_ + (sample - value_) * sample_period_fraction;
    }

    last_sample_timestamp_ = now;
  }

  float get_value() const { return value_; }
 private:
  static float get_fraction(const datetime::Milliseconds &p1,
                            const datetime::Milliseconds &p2) {
    return p1.count() / static_cast<float>(p2.count());
  }

  float calc_period_fraction(const datetime::Timestamp& now) {
    const auto sample_period = datetime::Milliseconds(now - last_sample_timestamp_);
    return std::min(
        1.0f,
        get_fraction(sample_period, settings_.period)
    );
  }

  MaxChangeRateFilterSettings settings_;
  datetime::Timestamp last_sample_timestamp_;
  float value_;
};
}