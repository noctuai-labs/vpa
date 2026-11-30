#! /usr/bin/python3

VERSION_FILE_PATH = "sources/version.txt"


with open(VERSION_FILE_PATH, "r") as f:
    version_str = f.read()

ver = [int(x) for x in version_str.split('.')]
ver[1] += 1
ver[2] = 0

with open(VERSION_FILE_PATH, "w") as f:
    f.write(".".join([str(x) for x in ver]))

