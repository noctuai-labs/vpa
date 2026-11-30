# VPA repository hooks

## Manage git client-side hooks

This directory was created to encourage to use git client-side hooks. To install the hooks locally it should be called:

`source install_custom_hooks.sh`

If you want to disable that hooks, they should be uninstalled with command:

`source uninstall_custom_hooks.sh`

To modify commit messages lint rules you can adjust the file `commitlint.config.js` according to: https://github.com/conventional-changelog/commitlint/blob/master/docs/reference-rules.md

## How to add new hooks

To add a new hook, first of all you should create in this directory a new script which will be used as a hook. Then you should modify `install_custom_hooks.sh` script to link your new script to proper git hook in `.git/hooks` folder. So far, it is done for `commit-msg` hook, treat it as an example. When you add a new hook, rememebr to modify `uninstall_custom_hooks.sh` accordingly as well.

## License

Project code is available under [AGPL-3.0-only](../LICENSE). A separate Enterprise license is available for proprietary use of our code.
