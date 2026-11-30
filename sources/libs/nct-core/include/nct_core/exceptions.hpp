#pragma once
#include <stdexcept>

namespace nct {

class NoctuaiError : public std::runtime_error {
 public:
  using runtime_error::runtime_error;
};

class NotImplementedError : public NoctuaiError {
 public:
  explicit NotImplementedError(const std::string &details = "") : NoctuaiError(details) {}
};

class InvalidArgument : public NoctuaiError {
 public:
  explicit InvalidArgument(const std::string &details = "") : NoctuaiError(details) {}
};

class InvalidStateError : public NoctuaiError {
 public:
  explicit InvalidStateError(const std::string &details = "") : NoctuaiError(details) {}
};

class UUIDAlreadyTakenError : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

class MaxNumSourcesReached : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

class TypeError : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

}
