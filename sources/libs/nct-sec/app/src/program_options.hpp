#pragma once
#include <boost/program_options.hpp>
#include <iostream>
#include <nct_core/log.hpp>

namespace nct {
namespace po = boost::program_options;

class ProgramOptions {
 public:
  ProgramOptions(int argc, char *argv[]) :
      argc(argc),
      argv(argv) {
    register_options();
  }

  bool parse() {
    try {
      po::store(
          po::command_line_parser(argc, argv)
              .options(description_)
              .positional(positional_options_description_)
              .run(),
          vm_);

      po::notify(vm_);

      if (vm_.count("help")) {
        std::cout << description_ << "\n";
        return false;
      }

      return true;
    } catch (const std::exception &ex) {
      Log::error(std::string("Failed to parse options. Reason: ") + ex.what() + ".");
      std::cout << description_ << "\n";
      quick_exit(EXIT_FAILURE);
    }
  }

  std::string mode;
  std::string secret;
  std::string input;
  std::string output;

 private:
  int argc;
  char **argv;
  po::variables_map vm_;
  po::options_description description_;
  po::positional_options_description positional_options_description_;

  void register_options() {
    description_.add_options()
        ("help,h", "Produce this help message.")
        ("input",
         po::value<std::string>(&input)->required(),
         "Input file path."
        )
        ("secret",
         po::value<std::string>(&secret)->required(),
         "Secret file path."
        )
        ("output",
         po::value<std::string>(&output)->required(),
         "Output file path."
        )
        ("mode",
         po::value<std::string>(&mode)->required(),
         "Mode: can be 'encrypt' or 'decrypt'"
        );

    positional_options_description_
        .add("mode", 1)
        .add("secret", 1)
        .add("input", 1)
        .add("output", 1);
  }
};
}