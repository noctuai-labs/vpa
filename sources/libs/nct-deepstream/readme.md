# Deepstream support package

## Quick summary

The pacakge consists of things that are specific to Deepstream Framework.
Those include Frames and Metadata - basically two critical things in the entire project. Both Frames and Metadata are implementing interfaces from Core, so it should be possible to get rid of Deepstream framework and replace it with something else if needed.

## Frames

Frames are quite problematic in their nature. There are differences between handling the frames interaction when plugins are running on PC/Server with discrete GPU and during execution on Jetson platform. Those differences should be handled inside this package.

Currently the code that is unique for jetson should be placed inside the preprocesor directives:

```c++
#ifdef __aarch64__
 // code specific for jetson
#else // optional
 // code for other platforms
#endif
```

## Metadata

## License

Project code is available under [AGPL-3.0-only](../../../LICENSE). A separate Enterprise license is available for proprietary use of our code.
