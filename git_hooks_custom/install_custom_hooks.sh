#!/bin/sh

pushd .. 1> /dev/null

#prepare commitlint
npm install --save-dev @commitlint/{config-conventional,cli}
#link "commit-msg" hook
cd ./.git/hooks
rm -f commit-msg.sample
ln -f ../../git_hooks_custom/commit-msg commit-msg

popd 1> /dev/null