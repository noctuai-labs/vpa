#pragma once
#include <nct_core/frames/frames.hpp>

namespace nct::frames {

class DummyFrame : public AFrame {
 public:
  DummyFrame() : AFrame("dummy"){};
  Resolution get_resolution() const override { return Resolution(); }
  buffer::Description get_buffer_description() const override { return buffer::Description(); }
  std::unique_ptr<AFrame> subframe(const AbsoluteBox &roi) override { return nullptr; }
  void save_to_file(const std::string &filename, const int quality) const override {}
};

class DummyBatchedFrames : public IBatchedFrames {
 public:
  explicit DummyBatchedFrames(int size) : frames(size) {}
  const AFrame &operator[](int index) const override { return frames[index]; }
  AFrame &operator[](int index) override { return frames[index]; }
  const AFrame &operator[](const StreamUUID &uuid) const override { throw NotImplementedError(); }
  AFrame &operator[](const StreamUUID &uuid) override { throw NotImplementedError(); }
  std::vector<buffer::Description> get_buffer_descriptions() const override {
    return std::vector<buffer::Description>();
  }
  size_t get_frame_count() const override { return frames.size(); }
  void add_frame(const AFrame &frame) override {
    // Empty stub
  }

  void save_to_files(const std::string &prefix, const int quality) const override {
    // Empty stub
  }
  std::unique_ptr<IBatchedFrames> clone() const override { return nullptr; }
  std::unique_ptr<IBatchedFrames> get_chunk(int begin_idx, int end_idx) const override { return nullptr; }
  std::unique_ptr<IBatchedFrames> filter(const std::set<UUID, std::less<>> &) override { return nullptr; }

 private:
  std::vector<DummyFrame> frames;
};
}