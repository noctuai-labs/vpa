# Source Block

This block is responsible for managing the sources. As the output it should produce decoded streams (video/x-raw) on the
output pads.

Every single stream should be on the separate pad.

The basic structure (shows how the relationships between pads):

![Source Block Structure](resources/source_block_structure.png)