#include "nct_sec/blob_scrambler.hpp"
#include <numeric>
#include <cstring>

namespace nct::sec {

bool is_order_consists_of_all_chunks(const BlobScrambler::Order& order) {
  auto tmp_order = BlobScrambler::Order(order);
  std::sort(tmp_order.begin(), tmp_order.end());

  auto expected = BlobScrambler::Order(order.size());
  std::iota(expected.begin(), expected.end(), 0);

  return tmp_order == expected;
}

void check_order_vector(const Blob& blob, const BlobScrambler::Order& order) {
  if (order.empty()) throw EmptyOrderError();
  if (!is_order_consists_of_all_chunks(order)) throw MissingChunksError();
  if (blob.size() % order.size() != 0) throw InvalidChunkSize();
}

auto calc_chunk_size(const Blob& blob, const BlobScrambler::Order& order) {
  auto chunk_size = blob.size() / order.size();

  if (chunk_size == 0) throw InvalidChunkSize();

  return chunk_size;
}



Blob BlobScrambler::scramble(const Blob &plain, const BlobScrambler::Order &order) {
  check_order_vector(plain, order);
  auto chunk_size = calc_chunk_size(plain, order);  // in bytes

  Blob scrambled(plain.size());
  auto scrambled_chunk_idx = 0;
  for (auto source_chunk_idx : order) {
    auto source_ptr = plain.data() + source_chunk_idx * chunk_size;
    auto dst_ptr = scrambled.data() + scrambled_chunk_idx * chunk_size;
    memcpy(dst_ptr, source_ptr, chunk_size);
    scrambled_chunk_idx++;
  }
  return scrambled;
}

Blob BlobScrambler::descramble(const Blob &scrambled, const BlobScrambler::Order &order) {
  check_order_vector(scrambled, order);
  auto chunk_size = calc_chunk_size(scrambled, order); // in bytes

  Blob plain(scrambled.size());
  auto scrambled_chunk_idx = 0;
  for (auto plain_chunk_idx : order) {
    auto source_ptr = scrambled.data() + scrambled_chunk_idx * chunk_size;
    auto dst_ptr = plain.data() + plain_chunk_idx * chunk_size;
    memcpy(dst_ptr, source_ptr, chunk_size);
    scrambled_chunk_idx++;
  }
  return plain;
}

}

