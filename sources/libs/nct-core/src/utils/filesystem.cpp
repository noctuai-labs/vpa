#include "nct_core/utils/filesystem.hpp"
#include "nct_core/log.hpp"

#include <sys/stat.h>
#include <fstream>

#include <date/date.h>

#include <fmt/format.h>
#include <fmt/ostream.h>
#include <filesystem>

namespace nct {

constexpr std::string_view LOG_TAG = "Filesystem";
namespace stdfs = std::filesystem;

bool Filesystem::exists(const std::string &path) {
  struct stat s{};
  return stat(path.c_str(), &s) == 0;
}

std::vector<char> Filesystem::read_file(const std::string &path) {
  auto file = std::ifstream(path, std::ios::binary);

  if (!exists(path)) {
    throw FileNotExist(path);
  }

  file.seekg(0, std::ifstream::end);
  auto file_size = file.tellg();
  file.seekg(0, std::ifstream::beg);

  std::vector<char> read_bytes(file_size);
  file.read(read_bytes.data(), file_size);

  return read_bytes;
}

std::string Filesystem::read_string(const std::string &path) {
  auto vec = read_file(path);

  return std::string(vec.begin(), vec.end());
}

void Filesystem::save_data(const std::vector<char> &data, const std::string &path) {
  save_data(data.data(), data.size(), path);
}

void Filesystem::save_data(const char *data, size_t bytes, const std::string &path) {
  auto directory_path = stdfs::path(path).parent_path();
  Log::debug(LOG_TAG, fmt::format("Saving data to: {}", path));

  if (stdfs::create_directories(directory_path)) {
    Log::debug(LOG_TAG, fmt::format("Created additional directory: {}", directory_path.string()));
  }

  auto file = std::ofstream(path, std::ios::binary);
  if (!file) {
    throw CannotOpenFile(path);
  }
  file.write(data, bytes);
}

Blob Filesystem::read_binary(const std::string &path) {
  if (!exists(path)) {
    throw FileNotExist(path);
  }

  std::ifstream file(path, std::ios::in | std::ios::binary);

  file.seekg(0, std::ifstream::end);
  auto size = file.tellg();
  Blob file_content(size);
  file.seekg(0, std::ifstream::beg);

  file.read((char *) file_content.data(), size);
  return file_content;
}

void Filesystem::save_binary(const Blob &data, const std::string &path) {
  save_data((char *) data.data(), data.size(), path);
}

void Filesystem::save_string(const std::string &path, const std::string &content) {
  save_data((char *) content.data(), content.size(), path);
}

std::string Filesystem::path_from_datetime(const datetime::Timestamp &timestamp,
                                           const datetime::TimeResolution &resolution) {
  auto dp = date::floor<date::days>(timestamp);
  auto ymd = date::year_month_day(dp);
  auto time = date::make_time(std::chrono::duration_cast<std::chrono::milliseconds>(timestamp - dp));

  if (resolution == datetime::TimeResolution::SECONDS) {
    return fmt::format("{}-{:02}-{:02}/{:02}:{:02}:{:02}",
                       ymd.year(),
                       static_cast<unsigned int>(ymd.month()),
                       static_cast<unsigned int>(ymd.day()),
                       time.hours().count(),
                       time.minutes().count(),
                       time.seconds().count());
  }

  if (resolution == datetime::TimeResolution::MINUTES) {
    return fmt::format("{}-{:02}-{:02}/{:02}:{:02}",
                       ymd.year(),
                       static_cast<unsigned int>(ymd.month()),
                       static_cast<unsigned int>(ymd.day()),
                       time.hours().count(),
                       time.minutes().count());
  }

  if (resolution == datetime::TimeResolution::HOURS) {
    return fmt::format("{}-{:02}-{:02}/{:02}",
                       ymd.year(),
                       static_cast<unsigned int>(ymd.month()),
                       static_cast<unsigned int>(ymd.day()),
                       time.hours().count());
  }

  throw InvalidArgument(fmt::format("Time resolution not supported"));
}

void Filesystem::create_dir_path_if_missing(const std::string &path) {
  auto directory_path = stdfs::path(path).parent_path();

  if (stdfs::create_directories(directory_path)) {
    Log::debug(LOG_TAG, fmt::format("Created additional directory: {}", directory_path.string()));
  }
}

std::string Filesystem::path_join(const std::string &p1, const std::string &p2) {
  Log::debug(LOG_TAG, fmt::format("Joining paths: [{} and {}]", p1, p2));
  auto joined = stdfs::path(p1) / stdfs::path(p2);
  Log::debug(LOG_TAG, fmt::format("joined: {}", joined));
  return joined.lexically_normal().string();
}

}

