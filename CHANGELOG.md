## 3.10.0 (2024-03-08)


### Features

* Add dynamic configuration of IntruderDetection model depends on SAHI availability (108076d)

## 3.9.3 (2024-03-07)


### Bug Fixes

* Reduce IntruderDetection model max batch size to manage to run all analytics together (b8a5f0b)

## 3.9.2 (2024-03-06)


### Bug Fixes

* Manually copy models missing on MLFlow to VPA app docker image (d0f6334)

## 3.9.1 (2024-03-05)


### Bug Fixes

* Fix inconsistency in IntruderDetection field name in message serializer (e910c01)

## 3.9.0 (2024-03-04)


### Bug Fixes

* Adjust VPA offline mode envs to OneApp (10cade8)
* Handle memory leak related to BusSignalContext in Pipeline class (c1ec527)
* Remove unnecessary "apt install cmake" in dev Docker file (d516ec0)
* Temporary adjustment of downloading some models (28bb0a1)


### Features

* Add automatic exit on a pipeline EOS in offline mode (19f41ec)
* Add IntruderDetectionPlugin to the analytics pipeline (e61f425)
* Add logging on each source EOS (5506a96)
* Add SAHICalculator and related tests (afa5e97)
* Add SAHIDecorator and adjust base class hierarchy (eab7c0b)
* Add serialization for IntruderDetection settings and telemetry (f55656a)
* Add skeleton of IntruderDetectionPlugin (80e5dae)
* Adjust IntruderDetection model (87eb2cd)
* First implementation of SAHICalculator (c2d0331)
* Implement IntruderdetectionWorkload (7a9fce3)
* Improve NMS algorithm (53008d1)
* Run NMS on entire frames in SAHI detection algorithm (e2ea69b)

## 3.8.3 (2023-12-14)


### Bug Fixes

* Cleanup runtime env variables (1947058)
* default value changed (263d4ae)
* Fix typo (6cdc809)

## 3.8.2 (2023-12-05)


### Bug Fixes

* Application offline mode with new muxer (31905fb)
* Reset the env variables for docker images (5d9f24f)

## 3.8.1 (2023-11-22)


### Bug Fixes

* Wildfire right bottom corner (37b6c26)

## 3.8.0 (2023-11-22)


### Features

* Add second look for wildfire (2c6f58b)

## 3.7.1 (2023-11-21)


### Bug Fixes

* Backend killing Wildfire app (4581fc9)
* Fix unused value - linter issue (9629783)

## 3.7.0 (2023-11-21)


### Features

* Add wildfire plugin option (7a36bdd)
* Allow for processing resolution change + enable wildfire as firesmoke (7812f2f)

## 3.6.1 (2023-11-15)


### Bug Fixes

* Add buffer probe after muxer to detect invalid buffers content (25a19c6)
* Fix linter error (ca1d464)

## 3.6.0 (2023-11-14)


### Features

* Remove unused StreamStatuses, not needed by backend (dd9f4f3)

## 3.5.3 (2023-11-09)


### Bug Fixes

* Fix unability to receive frames from streams while not using screen output (94b6698)

## 3.5.2 (2023-11-09)


### Bug Fixes

* Attempt to reduce artifacts on the stream - changed muxer (a1f62d4)

## 3.5.1 (2023-10-30)


### Bug Fixes

* Add missing total batch metric (66fc885)

## 3.5.0 (2023-10-30)


### Features

* Add extended metrics for Detector & FireSmoke (97cafa9)

## 3.4.0 (2023-10-30)


### Features

* Add num objects of interests metric for observability for ppe and fall (17e6bbc)

## 3.3.1 (2023-10-27)


### Bug Fixes

* Straighten the dependencies of the deepstream (2fb2d5c)

## 3.3.0 (2023-10-25)


### Features

* Allow for more streams than max batch size (0360f16)

## 3.2.0 (2023-10-25)


### Features

* Reduce size of runtime image (b3e2127)

## 3.1.1 (2023-10-23)


### Bug Fixes

* Handle license received signal in PipelineStarter class (77a3499)
* Separate structures of output for VPA online and offline mode (9da1d87)

## 3.1.0 (2023-10-20)


### Features

* Add asking for enabled analytics from backend (a3bfb05)
* Add detection of not enabled analytics (728ace0)
* Add one Application stream & settings handling (19e83b8)

## 3.0.0 (2023-10-18)


### ⚠ BREAKING CHANGES

* change API in communication with nct-renderer

### Features

* Add environment variable VPA_OFFLINE_FRAME_NAME_DIGITS (cefb190)
* Add frame number to FrameMeta class (6e15f20)
* Change frames dumps naming convention in offline mode (aa37dec)
* Change offline mode output directory (75b4240)
* Change telemetry output structure in noctuai_jpeg_sink plugin (75eaa71)

## 2.11.0 (2023-10-10)


### Features

* Add option to save output frames permanently (762a2d1)
* Handle VPA base offline mode (887c425)
* Manage frames timestamps in VPA offline mode (d2ff14f)
* Reorgnize structure of output in VPA offline mode (54c515e)

## 2.10.2 (2023-09-20)


### Bug Fixes

* Fix FireSmoke analytics hanging the pipeline (4d5aaa2)

## 2.10.1 (2023-09-14)


### Bug Fixes

* Change tracker settings (3115aa9)

## 2.10.0 (2023-09-14)


### Features

* Add total batch latency metric to observability (66f1497)

## 2.9.2 (2023-09-13)


### Bug Fixes

* Allow in enabled analyitcs for FireSmokeTunnel - to unify namings, or FiresmokeTunnel - for compatibility. (0239a13)

## 2.9.1 (2023-09-13)


### Bug Fixes

* Adjust FlareInspection detection bbox to monitoring zone (4b01c85)

## 2.9.0 (2023-09-12)


### Features

* Reorganize builds (a35572c)

## 2.8.2 (2023-09-07)


### Reverts

* Revert "fix: Change name "Flareinspection" to "Flareinspector" in communication messages structure" (42aaa98)

## 2.8.1 (2023-09-05)


### Bug Fixes

* Change name "Flareinspection" to "Flareinspector" in communication messages structure (8ad7d9b)

## 2.8.0 (2023-08-30)


### Features

* Implement Prometheus client in VPA application (189f426)

## 2.7.5 (2023-08-29)


### Bug Fixes

* Disable fps thtottlingh for milestone (5b559f7)

## 2.7.4 (2023-08-29)


### Bug Fixes

* Use double restart build (0d2ae45)

## 2.7.3 (2023-08-28)


### Bug Fixes

* Enable VPA_NUM_EXTRA_SURFACES variable to control (f41eb58)

## 2.7.2 (2023-08-24)


### Bug Fixes

* Fix crash during attemt to load outdated cached engine (d193f50)

## 2.7.1 (2023-08-09)


### Bug Fixes

* Add delay on startup (8d98e89)

## 2.7.0 (2023-08-08)


### Bug Fixes

* Change nct::settings::Stream class to aggregate struct (e37103f)
* Fix filling of a frame metadata (95eda84)


### Features

* Add configuration file yolox_flares.json (b690f73)
* Add flare detector to model runner factory (16ec66e)
* Add FlareDetector model (ce419a3)
* Add Flareinspection result structure (306292c)
* Add Flareinspection settings structure and related serializer class (8be079f)
* Add InferenceAreaCalculator class (4a0b143)
* Add serializer class for Flareinspection result structure (632b03f)
* Change bounding box type to RelativeBox in Flareinspection result structure (68f7e6e)
* Change ROI type in Flareinspection settings structure (14ba5aa)
* Fill telemetry data in Flareinspection plugin workload (f7635f4)
* Get detector model resolution from ADetectorModelRunner (5a5e7d3)
* Implement handling of many monitoring zones in Flareinspection plugin (77d4726)
* Update FlareDetector model version (3123295)
* Use a detector in Flareinspection plugin workload (3d7845f)
* Use Flareinspection settings and result data and corresponding serializers (0922979)

## 2.6.1 (2023-08-02)


### Bug Fixes

* Need to trigger auto build version update (b35e2ca)

## 2.6.0 (2023-08-02)


### Features

* Set the first confidence entry for newly tracked object in ppe (9e86023)

## 2.5.1 (2023-08-02)


### Bug Fixes

* Disable dual resetting source when frames are not flowing (fa145af)

## 2.5.0 (2023-08-02)


### Features

* Add option to change the jpeg compression qualuty of generated preview (6390ce5)
* Add option to select decoding compute hardware & set desired fps (68a8d00)

## 2.4.1 (2023-07-28)


### Bug Fixes

* Fix tracker behaviour on streams with different resolution than FullHD (6a382ce)

## 2.4.0 (2023-07-27)


### Features

* Allow for disabling the tracker component (9b3ed90)

## 2.3.1 (2023-07-25)


### Bug Fixes

* Usage of invalid label mapper for BedExit detector (d7cc4f1)

## 2.3.0 (2023-07-20)


### Features

* Add new FireSmokeTunnel model (8a8d40c)


### Reverts

* Revert "fix: Go back to cloud worker" (14ce802)

## 2.2.3 (2023-07-18)


### Bug Fixes

* Go back to cloud worker (ddba388)

## 2.2.2 (2023-07-18)


### Bug Fixes

* Jenkins build - invalid image tag (f955bbb)

## 2.2.1 (2023-07-17)


### Bug Fixes

* Jenkinsfile used invalid tag format (5542c02)
* Use new release cycle (b399983)

## 2.2.0 (2023-07-17)


### Bug Fixes

* Jenkinsfile used invalid tag format (5542c02)
* linter warning about calling virtual in destructor (801785f)
* Use new release cycle (b399983)
* linter warning about calling virtual in destructor (801785f)


### Features

* Adjust VPA repository to use docker compose from VPA standalone repository (2107dee)

## 2.1.1 (2023-07-11)


### Bug Fixes

* Allow for stream removal without restarting appliaction. (40e717f)
* Fix cmake option typo in init_build.sh (09600ee)

## 2.1.0 (2023-07-05)


### Bug Fixes

* Allow for inference greater than model max batch size (f33666c)
* Fix nullptr dereference in firesmoke tunnel (da07626)
* Unify FireSmoke namings (its fix, not breaking change since it wasnt used outside yet) (b6784a3)


### Features

* Update PPE models (559fdfb)
* Use PPE time based smoothing (c31709a)

## 2.0.3 (2023-06-30)


### Bug Fixes

* Jenkinsfile docker publish syntax error (ac43738)

## 2.0.2 (2023-06-30)


### Bug Fixes

* Skipping build (a337fe3)

## 2.0.1 (2023-06-30)


### Bug Fixes

* Fix Jenkins not doing the release build (9e67bb2)

## 1.17.2 (2023-06-22)


### Bug Fixes

* Use semantic versioning auto plugin - this fixes up the versioning (19bfe3c)
