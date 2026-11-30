# Runtime image

In order to strip down the weight of the runtime image size we are building images by ourselves.
The docker image is based on the sources from [here](https://github.com/NVIDIA-AI-IOT/deepstream_dockers/blob/main/x86_64/ubuntu_base_runtime/Dockerfile).

## Important notice

Whenever there will be an update from Nvidia Deepstream the dependencies installed in this runtime will need to be revised and updated accordingly.

The given image is greatly tailored to our needs, hence it reduces overall roughly by half.

## License

Project code is available under [AGPL-3.0-only](../LICENSE). A separate Enterprise license is available for proprietary use of our code.
