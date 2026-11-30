#pragma once
#include <nct_core/exceptions.hpp>
#include <nct_core/utils/uuid.hpp>
#include <nct_settings/analytics.hpp>

namespace nct::adm {

class AnalyticAlreadyEnabled : public NoctuaiError {
 public:
  explicit AnalyticAlreadyEnabled(const UUID &stream_uuid);
};

class AnalyticWasNotEnabled : public NoctuaiError {
 public:
  explicit AnalyticWasNotEnabled(const UUID &stream_uuid, const Analytics& analytics);
};

class UnknownStreamError : public NoctuaiError {
 public:
  explicit UnknownStreamError(const UUID &stream_uuid);
};

class StreamAlreadyRegistered : public NoctuaiError {
 using NoctuaiError::NoctuaiError;
};
}