#! /usr/bin/python3
import argparse
import re

import yaml

CUDA_WARNING_RE = re.compile(
    "^(language not recognized: 'cu')|(unsupported option '--generate-code=arch=.*)|(unable to handle compilation, expected exactly one compiler job in)|(unknown argument: '-forward-unknown-to-host-compiler')")
EXTERNAL_WARNING_RE = re.compile(
    "(^/data/\.cpm-cache/)|(^/workspace/(sources/)?\.cpm-cache/)|(^/usr/include/)|(^/usr/bin/)|(^/workspace/sources/build/_deps)|(^/usr/lib)")

parser = argparse.ArgumentParser(description="""
Validate clang-tidy output.
Script is ignoring the output from CMake CUDA parts.
""")
parser.add_argument('path', type=str,
                    help='Path to clang-tidy report file')


def parse_file(path):
    with open(path, "r") as f:
        parsed_file = yaml.safe_load(f)

    return parsed_file


def is_cuda_warninng(item):
    message = item["DiagnosticMessage"]["Message"]

    return re.match(CUDA_WARNING_RE, message)


def is_external_warning(item):
    path = item["DiagnosticMessage"]["FilePath"]

    if path == "":
        return True

    return re.match(EXTERNAL_WARNING_RE, path)


def remove_external_warnings(report):
    report["Diagnostics"] = [x for x in report["Diagnostics"] if not is_external_warning(x)]


def remove_cuda_warnings(report):
    report["Diagnostics"] = [x for x in report["Diagnostics"] if not is_cuda_warninng(x)]


def print_error_messages(messages):
    for message in messages:
        print("""----------------------------------
Type: {}
Message: {}
File: {}
""".format(
            message["DiagnosticName"],
            message["DiagnosticMessage"]["Message"],
            message["DiagnosticMessage"]["FilePath"])
        )


print("""
=====================
Parsing and filtering clang-tidy output
=====================
""")
args = parser.parse_args()

report_content = parse_file(args.path)
remove_cuda_warnings(report_content)
remove_external_warnings(report_content)

if len(report_content["Diagnostics"]) == 0:
    print("No linter errors found.")
    exit(0)
else:
    print_error_messages(report_content["Diagnostics"])
    exit(-1)
