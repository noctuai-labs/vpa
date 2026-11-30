#!/usr/bin/python3

VERSION_FILENAME = "../version.txt"
CMAKE_VERSION_FILENAME = "Version.cmake"

CMAKE_VER_TEMPLATE = '''set("PROJECT_VERSION_MAJOR" {0})
set("PROJECT_VERSION_MINOR" {1})
set("PROJECT_VERSION_PATCH" {2})
set("PROJECT_VERSION" "{0}.{1}.{2}")
'''


with open(VERSION_FILENAME, 'r') as f:
    version_txt = f.read()

ver = version_txt.strip().split('.')
content_to_save = CMAKE_VER_TEMPLATE.format(ver[0], ver[1], ver[2])

with open(CMAKE_VERSION_FILENAME, 'w') as f:
    f.write(content_to_save)
