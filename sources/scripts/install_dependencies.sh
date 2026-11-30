apt autoremove libopencv-* -y && \
apt-get remove cmake -y &&\
rm -rf /usr/local/bin/cmake &&\
apt-get install -y \
  cmake \
  gdbserver && \
apt-get -o Dpkg::Options::="--force-overwrite" \
  install -y \
  opencv-libs=4.5.1-cu11.7-r7 \
  opencv-dev=4.5.1-cu11.7-r7 \
  opencv-scripts=4.5.1-cu11.7-r7 \
  opencv-licenses=4.5.1-cu11.7-r7 && \
apt-get install -y \
  boost \
  googletest \
  googlebenchmark \
  avro-cpp \
  spdlog \
  libfmt-dev \
  librdkafka \
  libcurl4-openssl-dev \
  clipper2=1.0.6
