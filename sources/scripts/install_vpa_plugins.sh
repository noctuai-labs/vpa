#!/bin/bash

VPA_VERSION=$1

case "$2" in
  "all")
    apt-get install -y \
        noctuai-plugins-appearance-anomaly=${VPA_VERSION} \
        noctuai-plugins-falldetection=${VPA_VERSION} \
        noctuai-plugins-ppe=${VPA_VERSION} \
        noctuai-plugins-detector=${VPA_VERSION} \
        noctuai-plugins-firesmoke=${VPA_VERSION} \
        noctuai-plugins-tunnel-firesmoke=${VPA_VERSION} \
        noctuai-plugins-flareinspection=${VPA_VERSION} \
        noctuai-plugins-wildfire=${VPA_VERSION} \
        noctuai-plugins-pose-estimation=${VPA_VERSION} \
        noctuai-plugins-action-classification=${VPA_VERSION} \
        noctuai-libs-models-fall-classifiers=${VPA_VERSION} \
        noctuai-libs-models-ppe-classifiers=${VPA_VERSION} \
        noctuai-libs-models-firesmoke-classifiers=${VPA_VERSION} \
        noctuai-libs-models-firesmoke-tunnels-classifiers=${VPA_VERSION} \
        noctuai-libs-models-detectors=${VPA_VERSION} \
        noctuai-libs-models-detectors-yolox-s-healthcare=${VPA_VERSION} \
        noctuai-libs-appearance-anomaly-classifiers=${VPA_VERSION} \
        noctuai-libs-models-pose-estimators=${VPA_VERSION} \
        noctuai-libs-action-classifiers=${VPA_VERSION}
        ;;
  "firesmoke-tunnel")
    apt-get install -y \
        noctuai-plugins-tunnel-firesmoke=${VPA_VERSION} \
        noctuai-libs-models-firesmoke-classifiers=${VPA_VERSION} \
        noctuai-libs-models-firesmoke-tunnels-classifiers=${VPA_VERSION}
    ;;
  "firesmoke")
    apt-get install -y \
        noctuai-plugins-firesmoke=${VPA_VERSION} \
        noctuai-libs-models-firesmoke-classifiers=${VPA_VERSION} \
        noctuai-libs-models-firesmoke-tunnels-classifiers=${VPA_VERSION}
    ;;
  "wildfire")
    apt-get install -y \
        noctuai-plugins-wildfire=${VPA_VERSION} \
        noctuai-libs-models-firesmoke-classifiers=${VPA_VERSION}
    ;;
  "flareinspection")
    apt-get install -y \
        noctuai-plugins-flareinspection=${VPA_VERSION} \
        noctuai-libs-models-firesmoke-classifiers=${VPA_VERSION}
    ;;
  "falldetection")
    apt-get install -y \
        noctuai-plugins-falldetection=${VPA_VERSION} \
        noctuai-plugins-detector=${VPA_VERSION} \
        noctuai-libs-models-fall-classifiers=${VPA_VERSION} \
        noctuai-libs-models-fall-classifiers-hospitals=${VPA_VERSION} \
        noctuai-libs-models-detectors=${VPA_VERSION} \
        noctuai-libs-models-detectors-yolox-s-healthcare=${VPA_VERSION}
    ;;
  "ppe")
    apt-get install -y \
        noctuai-plugins-ppe=${VPA_VERSION} \
        noctuai-plugins-detector=${VPA_VERSION} \
        noctuai-libs-models-detectors=${VPA_VERSION} \
        noctuai-libs-models-ppe-classifiers=${VPA_VERSION} \
        noctuai-libs-models-detectors-yolox-s-healthcare=${VPA_VERSION}
    ;;
  "bed-exit")
    apt-get install -y \
        noctuai-plugins-bed-exit=${VPA_VERSION} \
        noctuai-plugins-detector=${VPA_VERSION} \
        noctuai-libs-models-detectors=${VPA_VERSION} \
        noctuai-libs-models-detectors-yolox-s-healthcare=${VPA_VERSION}
    ;;
  "empty")
    ;;
  *)
    ;;
esac