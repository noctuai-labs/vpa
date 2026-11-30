FROM registry.dev.noctuai.com/nvcr/deepstream:6.2-devel

LABEL NAME="Deepstream devel container"

WORKDIR /tmp/

## install cmake in latest version
RUN rm /usr/local/bin/cmake &&\
    wget https://github.com/Kitware/CMake/releases/download/v3.24.2/cmake-3.24.2.tar.gz &&\
    tar -zxvf cmake-3.24.2.tar.gz &&\
    cd cmake-3.24.2 &&\
    ./bootstrap && make -j20 install &&\
    cd .. &&\
    rm -rf cmake-3.24.2
## end of installing cmake version

## install mlflow libraries & kafka utilities for python
COPY noctuai-mlflow-tracking/ /opt/noctuai/noctuai-mlflow-tracking
RUN pip install /opt/noctuai/noctuai-mlflow-tracking && \
    pip install kafka-python

COPY nexus_apt_login.sh nexus_apt_logout.sh /tmp/

RUN --mount=type=secret,id=NEXUS_PASSWD \
    --mount=type=secret,id=NEXUS_LOGIN \
    ./nexus_apt_login.sh `cat /run/secrets/NEXUS_LOGIN` `cat /run/secrets/NEXUS_PASSWD` && \
    apt autoremove libopencv-* -y && \
    apt-get -o Dpkg::Options::="--force-overwrite" install -y \
    opencv-libs=4.7.0-cu11.8-r1\
    opencv-dev=4.7.0-cu11.8-r1  \
    opencv-scripts=4.7.0-cu11.8-r1 \
    opencv-licenses=4.7.0-cu11.8-r1 && \
    ./nexus_apt_logout.sh

## Deepsteam additional packages

RUN apt-get update && \
    apt install -y ssh \
    clang-tidy-10 \
    python3-yaml \
    gdbserver \
    libtbb-dev \
    libcurl4-openssl-dev

ENV GST_PLUGIN_PATH=/opt/noctuai/gst-plugins
ENV LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/opt/noctuai/lib/:/opt/nvidia/deepstream/deepstream/lib/:/usr/local/cuda/targets/x86_64-linux/lib/stubs/:/usr/lib/x86_64-linux-gnu/
ENV CPM_SOURCE_CACHE=/workspace/.cpm-cache
ENV VPA_SINK_MODE=JPEG_FILE
ENV USE_NEW_NVSTREAMMUX=no
ENV VPA_LOG_LEVEL=4
ENV BOOTSTRAP_SERVERS_ENV="kafka1:9092,kafka2:9092,kafka3:9092"

WORKDIR /workspace