#!/bin/sh

pushd .. 1> /dev/null

cd ./.git/hooks
# to uninstall any hook rename it with ".sample" postfix
mv -f commit-msg commit-msg.sample

popd 1> /dev/null