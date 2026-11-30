#pragma once
#include <nct_core/binary.hpp>
#include <nct_core/exceptions.hpp>

namespace nct::sec {

class BlobScrambler {
 public:
  typedef std::vector<size_t> Order;
  static Blob scramble(const Blob &plain, const Order &order);
  static Blob descramble(const Blob &scrambled, const Order &order);
};

class ScramblingError : public NoctuaiError {
  using NoctuaiError::NoctuaiError;
};

class InvalidChunkSize : public ScramblingError {
 public:
  InvalidChunkSize() : ScramblingError("Blob size must be divisible by the chunk size inferred from order.") {};
};

class EmptyOrderError : public ScramblingError {
 public:
  EmptyOrderError() : ScramblingError("Order must not be empty.") {}
};

class MissingChunksError : public ScramblingError {
 public:
  MissingChunksError() : ScramblingError("Scrambling order must have all the byte chunks provided.") {}
};
}