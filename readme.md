<style>
table{
    width:100%;
    table-layout: fixed;
}
</style>

# Video Processing Application

## Building the application

The whole build takes place inside the docker container. This repository does not contain model binary files, it uses the MLFLOW model registry to download the artifacts during build stage.

`sources/Dockerfile.x86` is the Dockerfile to build the main application image. This contains the Docker multi-stage build, where first inside the development container the binaries with models are built, and then only moved to the runtime image.


### Required secrets:

#### MLFlow credentials

file: `mlflow.env` 

```
MLFLOW_TRACKING_USERNAME=<your mlflow uname>
MLFLOW_TRACKING_PASSWORD=<your mlflow passwd>
AZURE_STORAGE_CONNECTION_STRING=DefaultEndpointsProtocol=https;...
```

#### Nexus apt registry credentials


## Release

Requirements: 
In order to create the release tag with the auto-generated `CHANGELOG.md` you need to have `node.js` and `npm` installed.

Perquisites:

1. Download the [latest LTS version of Node](https://nodejs.org/en/download)
2. Run the `npm install` in the main directory to obtain the release packages

Generate release:

Run:

```bash
git checkout develop
git pull origin develop
npx semantic-release  # it pushes the release commit with tag to develop branch under the hood.
```

This set of commands looks to the git log and generates changelog from the latest tag (expected tag format: v*.*.*). Then it creates a release commit with changelog and bumped `sources/version.txt` file.
The next action is performed by Jenkins - it checks for newly created tags and then builds `-dev` docker image.

**Important:** Release will be triggered from develop branch.

## Installation structure

```
/opt/
    /noctuai/               # main install dir
        /libs/              # libs shared objects
            /configs/       # configurations of libs
        /gst-plugins/       # gstreamer plugins shared objects
            /configs/       # gstreamer plugins configurations
        /configs/           # lib configurations
            /
        /models/
            /detectors/
            /
```

## Application environment variables


### Analytic (common)

| Name                         | Category         | Description                          | Values                                                                                           |
| ---------------------------- | ---------------- | ------------------------------------ | ------------------------------------------------------------------------------------------------ |
| `VPA_ENABLED_ANALYTICS`      | EnabledAnalytics | Set of enabled analytics             | "BedExit", "FallDetection", "PPE", "FireSmoke", "FireSmokeTunnel", "FlareInspection", "Wildfire", "IntruderDetection" |
| `VPA_DETECTOR_MODEL_VARIANT` | ModelVariant     | Set detector configuration           | "BedExit", "FallDetection", "PPE", "OriginalYoloxS" - default is "BedExit"                       |
| `VPA_USE_TRACKER`            | AnalyticConfig   | To use or not to use the tracker     | "YES", "NO", default is "YES"                                                                    |
| `VPA_SOURCE_FPS`             | AnalyticConfig   | Input stream framerate, default: 5.0 | 0.1 - 30.0, floating point                                                                       |

#### Fire Smoke

| Name                              | Category | Description                                                           | Values             |
| --------------------------------- | -------- | --------------------------------------------------------------------- | ------------------ |
| `VPA_FIRESMOKE_SMOOTHING_TIME_MS` | Analytic | Sets the time base for smoothing (fire & smoke are threated the same) | int: default: 2000 |


#### Fire Smoke Tunnel

| Name                                     | Category | Description                                                           | Values             |
| ---------------------------------------- | -------- | --------------------------------------------------------------------- | ------------------ |
| `VPA_FIRESMOKE_TUNNEL_SMOOTHING_TIME_MS` | Analytic | Sets the time base for smoothing (fire & smoke are threated the same) | int: default: 2000 |


#### Wildfire

| Name                             | Category | Description                                                           | Values             |
| -------------------------------- | -------- | --------------------------------------------------------------------- | ------------------ |
| `VPA_WILDFIRE_SMOOTHING_TIME_MS` | Analytic | Sets the time base for smoothing (fire & smoke are threated the same) | int: default: 2000 |


#### PPE

| Name                                   | Category | Description                                                           | Values              |
| -------------------------------------- | -------- | --------------------------------------------------------------------- | ------------------- |
| `VPA_PPE_SMOOTHING_TIME_MS`            | Analytic | Sets the time base for smoothing (vest & helmet are treated the same) | int: default: 1000  |
| `VPA_PPE_HARD_HAT_STARTING_CONFIDENCE` | Analytic | Sets the initial confidence for fresh tracker entry for the hard hat  | float: default: 1.0 |
| `VPA_PPE_VEST_STARTING_CONFIDENCE`     | Analytic | Sets the initial confidence for fresh tracker entry for the vest      | float: default: 1.0 |

#### FallDetection

| Name                                | Category     | Description             | Values                            |
| ----------------------------------- | ------------ | ----------------------- | --------------------------------- |
| `VPA_FALL_CLASSIFIER_MODEL_VARIANT` | ModelVariant | Set model configuration | "Hospital", "Standard", "Default" |

#### IntruderDetection

| Name                                | Category     | Description             | Values                            |
| ----------------------------------- | ------------ | ----------------------- | --------------------------------- |
| `VPA_SAHI_ENABLED` | Analytic | Toggle decides if SAHI algorithm is enabled ("True") or not ("False") | string: "True", "False", default: "True" |
| `VPA_SAHI_RESOLUTION` | Analytic | Resolution of each inset cropped from stream frame in SAHI detection algorithm | string: in format "WidthxHeight", default: "320x320" |
| `VPA_SAHI_OVERLAP_X` | Analytic | Overlap value (defined as ratio of overlapping part width to inset width) in X axis direction in SAHI detection algorithm | float: 0.0-1.0, default: 0.2 |
| `VPA_SAHI_OVERLAP_Y` | Analytic | Overlap value (defined as ratio of overlapping part height to inset height) in Y axis direction in SAHI detection algorithm | float: 0.0-1.0, default: 0.2 |


### System level

| Name                    | Category           | Description                                                                                                  | Values                                                  |
| ----------------------- | ------------------ | ------------------------------------------------------------------------------------------------------------ | ------------------------------------------------------- |
| `VPA_SINK_MODE`         | PipelineConfig     | Set the application sink type                                                                                | "NONE", "JPEG_FILE", "SCREEN_TILED", "SCREEN_SEPARATED" |
| `VPA_JPEG_OUT_DIR`      | PipelineConfig     | Set app jpeg output path (base)                                                                              | `/workspace/output/`                                    |
| `VPA_JPEG_OUT_RES`      | PipelineConfig     | Set the application jpeg sink resolution                                                                     | `1280x720`                                              |
| `VPA_JPEG_OUT_QUALITY`  | PipelineConfig     | Sets the jpeg quality for preview generation, range: 1 - 100, higher means better quality and heavier images | 50                                                   |
| `VPA_OFFLINE_FRAME_NAME_DIGITS`  | PipelineConfig     | Decides how many digits are used to write a frame number name in an offline mode, e.g. in case of 6 digits frame number 1 is saved as "frame_000001". This way it determines max. number of frames to save | int: >=6, default: 6 
| ~~`HOST_OS`~~           | ~~PipelineConfig~~ | ~~In case of Windows, VPA needs to switch to software decoding~~                                             | ~~"Windows", "Linux"~~                                  |
| `VPA_DECODING_COMPUTE`  | PipelineConfig     | CPU or GPU decoding mode. Default is `GPU`                                                                   | "CPU", "GPU"                                            |
| `VPA_LOG_LEVEL`         | AppConfig          | Log level, 1:error, 2:warn, 3:info, 4:debug, 5:trace                                                         | int: 1 - 5, default: 3                                  |
| `VPA_STARTUP_DELAY_SEC` | AppConfig          | The delay time on the application startup. In seconds                                                        | int. default: 3                                         |
| `VPA_OFFLINE_AUTOMATIC_EXIT_DELAY_SEC` | AppConfig          | The delay time (in seconds) after the analysis is finished when the application in offline mode automatically exits.                                                        | int. default: 3                                         |
| `VPA_RESET_SOURCE`      | AppConfig          | Do application use double reset in case of stream problems                                                   | 'yes', 'no', default: 'no'                              |
| `VPA_PROMETHEUS_PORT`   | AppConfig          | The port on which Prometheus server shares data                                | int (not well-known port number. e.g. > 1023), default: 9876                            |

#### RTSP Streams

| Name                           | Category     | Description                                                                  | Values                                    |
| ------------------------------ | ------------ | ---------------------------------------------------------------------------- | ----------------------------------------- |
| `VPA_RTP_TRANSPORT_PROTOCOL`   | StreamConfig | Set the transport protocol (default for all streams. Can be overridden)      | "tcp-udp", "tcp-only". default: "tcp-udp" |
| `VPA_RTSP_DROP_FRAME_INTERVAL` | StreamConfig | Set the drop frame interval base (default for all streams. Can be overridden) | int: 0-30, default: 5                     |

## OFFLINE mode

VPA can run in offline mode, in this purpose it should be invoked with `--offline` flag. It is assumed that VPA should be used in offline mode together with `--sink_mode=JPEG_FILE` output mode, then output frames can be found in a container under `/workspace/output/stream_name/`. Other output modes are allowed but some frames can be dropped (as a result e.g. an output movie would seem to be speed up). To retrieve as output all frames from input video, the following things should be assured:

1. Run with `--sink_mode=JPEG_FILE` output mode.
2. Environment variable **VPA_RTSP_DROP_FRAME_INTERVAL** set to 0
3. Environment variable **VPA_SOURCE_FPS** set to value higher than a movie FPS, e.g. VPA_SOURCE_FPS=1000.0

A path to a movie to analyze in offline mode should by specified in configuration file (`-s` flag) as a URI, i.e. it should start with `file://`. Remember that a movie file from local repository directory is mounted under `/workspace` in a container, so eventually the URI should start with `file:///workspace`.

Example command (run in `/workspace/source`):

`/opt/noctuai/bin/video_processing_app --offline -s example_config.json --sink_mode=JPEG_FILE`

### How to run VPA offline

For a convinience of using VPA in offline mode it was created a subdirectory `/vpa_offline` as a place to run already pulled VPA container (so you do not have to build the application). First of all, you should pull a container with desired version of VPA application. Example command:

`docker pull registry.dev.noctuai.com/nct/nct-vpa-standalone:3.0.0-dev`

Note that described offline mode concerns VPA **since version 3.0.0**

Then you should navige to `/vpa_offline` and copy there a movie which will be an input for VPA offline. Name of the movie should be specified in `video_input.json` configuration fila as URI. Moreover, you can change analytic settings by modification of `analytics` section of `video_input.json` file. If you need to change environment varaible for a VPA container, you can do that via other file `vpa_offline.env`. Then just run `run_vpa_offline_container.sh` with name of a desired VPA container, e.g.:

`./run_vpa_offline_container.sh registry.dev.noctuai.com/nct/nct-vpa-standalone:2.11.0-dev`

You will be moved to the container terminal under `/workspace`. From there run:

`./run_vpa_offline_app.sh`

and VPA app in offline mode will be started. You can interrupt working of the containter by `Ctrl+C` and `exit` command. Output metadata files (.json) and frames (.jpg) will be placed under `/vpa_offline/output/stream_name`, where `stream_name` can be specified also via `video_input.json` and by default it is `VPA_offline_input`. The container creates also another output directories: `.engine-cache/` and `logs`.

Directory `.engine-cache/` stores alredy build TRT engines, it should not be deleted because it significantly improve speed of VPA app.
**REMEMBER!** The first run of the application in offline mode for each analytic **should start with a great delay** because TRT engine will be built, you will have to wait even a few minutes befeore VPA starts to process a video file.

## Other topics

1. [Pipeline](docs/video_processing_app.md)

## Models and test data

This source release omits the model weights, camera images and test tensors
stored in Git LFS, as well as the encrypted model backups. Supply the models
and fixtures separately where the build, container or tests expect them.

## License

The project code is available for research and commercial use under the [GNU Affero General Public License version 3 only](LICENSE) (`AGPL-3.0-only`). We also offer a separate Enterprise license for use of our code on proprietary terms. Third-party components retain their respective licenses.


## Public training datasets

[Download the Noctuai project datasets on Google Drive](https://drive.google.com/drive/folders/1M8r6p14EwQXQ1n--ThCsZk-4T4bJw6UL). The 2 December 2026 sample contains four synthetic fire and smoke images and their 15 annotations. The archive includes the dataset description, attribution and CC BY 4.0 license. Project: POIR.01.01.01-00-0611/20.
