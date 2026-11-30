#pragma once
#include <string>
#include <vector>
#include <nct_core/exceptions.hpp>
#include <nct_core/binary.hpp>
#include <nct_core/time.hpp>

namespace nct {

/**
 * An ulitity class for dealing with the filesystem.
 */
class Filesystem {
 public:
  static bool exists(const std::string &path);

  static std::vector<char> read_file(const std::string &path);

  static std::string read_string(const std::string &path);

  static void save_string(const std::string &path, const std::string &content);

  static Blob read_binary(const std::string &path);

  static void save_binary(const Blob &data, const std::string &path);

  static void save_data(const std::vector<char> &data, const std::string &path);

  static void save_data(const char *data, size_t bytes, const std::string &path);

  static std::string path_from_datetime(const datetime::Timestamp &timestamp,
                                        const datetime::TimeResolution &resolution);

  static void create_dir_path_if_missing(const std::string &path);

  static std::string path_join(const std::string &p1, const std::string &p2);
};

class FileNotExist : public NoctuaiError {
 public:
  explicit FileNotExist(const std::string &path_) : NoctuaiError("File [" + path_ + "] does not exist"), path(path_) {}
  std::string path;
};

class CannotOpenFile : public NoctuaiError {
 public:
  explicit CannotOpenFile(const std::string &path) : NoctuaiError("File [" + path + "] cannot be opened") {}
};
}