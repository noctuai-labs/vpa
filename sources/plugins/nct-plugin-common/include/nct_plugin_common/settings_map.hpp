#pragma once
#include <nct_administration/context.hpp>
#include <nct_settings/analytics/module.hpp>
#include <nct_core/utils/uuid.hpp>

#include <functional>

namespace nct::settings {

template<typename T>
class ISettingsAccessor {
 public:
  virtual ~ISettingsAccessor() = default;

  [[nodiscard]] virtual T get(const StreamID stream_id) const = 0;
  [[nodiscard]] virtual T get(const UUID &stream_uuid) const = 0;
};

template<typename RawT, typename TransformedT>
class SettingsModuleAccessor : public ISettingsAccessor<TransformedT> {
 public:
  explicit SettingsModuleAccessor(const Module<RawT> &module, std::function<TransformedT(const RawT &)> transformer)
      : module_(module),
        transformer_(transformer) {}

  TransformedT get(const StreamID stream_id) const override {
    const auto &stream_uuid = get_stream_uuid(stream_id);

    return get(stream_uuid);
  }

  TransformedT get(const UUID &stream_uuid) const override {
    return transformer_(get_settings_for_stream(stream_uuid));
  }
 private:
  const Module<RawT> &module_;
  const std::function<TransformedT(const RawT &)> transformer_;

  const UUID &get_stream_uuid(const StreamID &id) const {
    static const auto &adm_ctx = adm::Context::get_instance();
    return adm_ctx.stream_id_resolver.get(id);
  }

  const RawT &get_settings_for_stream(const UUID &stream_uuid) const {
    auto settings_it = module_.analytic_settings.find(stream_uuid);

    if (settings_it != module_.analytic_settings.end()) {
      return settings_it->second;
    }

    return module_.default_settings;
  }
};

}