# Environment variables

- [Environment variables](#environment-variables)
  - [Analytic](#analytic)
    - [Common](#common)
      - [`VPA_ENABLED_ANALYTICS`](#vpa_enabled_analytics)
      - [VPA\_USE\_TRACKER](#vpa_use_tracker)
    - [Fire Smoke](#fire-smoke)
      - [VPA\_FIRESMOKE\_SMOOTHING\_TIME\_MS](#vpa_firesmoke_smoothing_time_ms)
    - [Fire Smoke Tunnel](#fire-smoke-tunnel)
      - [VPA\_FIRESMOKE\_TUNNEL\_SMOOTHING\_TIME\_MS](#vpa_firesmoke_tunnel_smoothing_time_ms)
    - [Wildfire](#wildfire)
      - [VPA\_WILDFIRE\_SMOOTHING\_TIME\_MS](#vpa_wildfire_smoothing_time_ms)
    - [PPE](#ppe)
      - [`VPA_PPE_SMOOTHING_TIME_MS`](#vpa_ppe_smoothing_time_ms)
      - [VPA\_PPE\_HARD\_HAT\_STARTING\_CONFIDENCE](#vpa_ppe_hard_hat_starting_confidence)
      - [VPA\_PPE\_VEST\_STARTING\_CONFIDENCE](#vpa_ppe_vest_starting_confidence)
    - [FallDetection](#falldetection)
      - [VPA\_FALL\_CLASSIFIER\_MODEL\_VARIANT](#vpa_fall_classifier_model_variant)
  - [System](#system)
    - [Commons](#commons)
      - [VPA\_IS\_DECLARATIVE\_SOURCE\_FPS\_ENABLED](#vpa_is_declarative_source_fps_enabled)
      - [VPA\_SOURCE\_FPS](#vpa_source_fps)
      - [VPA\_RTSP\_DROP\_FRAME\_INTERVAL](#vpa_rtsp_drop_frame_interval)
      - [VPA\_RESET\_SOURCE](#vpa_reset_source)
      - [VPA\_RTP\_TRANSPORT\_PROTOCOL](#vpa_rtp_transport_protocol)
      - [VPA\_SINK\_MODE](#vpa_sink_mode)
      - [VPA\_JPEG\_OUT\_DIR](#vpa_jpeg_out_dir)
      - [VPA\_JPEG\_OUT\_RES](#vpa_jpeg_out_res)
      - [VPA\_JPEG\_OUT\_QUALITY](#vpa_jpeg_out_quality)
      - [VPA\_OFFLINE\_FRAME\_NAME\_DIGITS](#vpa_offline_frame_name_digits)
      - [VPA\_DECODING\_COMPUTE](#vpa_decoding_compute)
      - [VPA\_LOG\_LEVEL](#vpa_log_level)
      - [VPA\_STARTUP\_DELAY\_SEC](#vpa_startup_delay_sec)
      - [VPA\_PROMETHEUS\_PORT](#vpa_prometheus_port)
      - [VPA\_OFFLINE\_FRAME\_NAME\_DIGITS](#vpa_offline_frame_name_digits-1)

## Analytic

### Common

#### `VPA_ENABLED_ANALYTICS`

Specifies the analytics to be enabled. In order for it to work the VPA must be in `VPA_ONE_APP=no` or `offline` mode. Value is just a comma separated list of analytic names.

```yml
type: string
default: ''
allowed:
    - BedExit
    - FallDetection
    - PPE
    - FireSmoke
    - FireSmokeTunnel
    - FlareInspection
    - Wildfire
```


#### VPA_USE_TRACKER

Variable to define if system should enable tracker. If is set to no, all detections created by `nct-detector` plugin will have an monotonically raising ID's. This setting is propagated to all analytic plugins.

```yml
type: string
default: yes
allowed: [yes, no]
```

### Fire Smoke

#### VPA_FIRESMOKE_SMOOTHING_TIME_MS

Sets the time base for smoothing (fire & smoke are threated the same).

```yml
type: int
default: 2000
```


### Fire Smoke Tunnel

#### VPA_FIRESMOKE_TUNNEL_SMOOTHING_TIME_MS

Sets the time base for smoothing (fire & smoke are threated the same).

```yml
type: int
default: 2000
```


### Wildfire

#### VPA_WILDFIRE_SMOOTHING_TIME_MS

Sets the time base for smoothing (fire & smoke are threated the same).

```yml
type: int
default: 2000
```


### PPE

#### `VPA_PPE_SMOOTHING_TIME_MS`

Sets the time base for smoothing (vests & helmets are treated the same).

```yml
type: int
default: 1000
```
#### VPA_PPE_HARD_HAT_STARTING_CONFIDENCE

Sets the initial confidence for fresh tracker entry for the hard hat.

```yml
type: float
default: 1.0
allowed: [0.0, 1.0]
```

#### VPA_PPE_VEST_STARTING_CONFIDENCE

Sets the initial confidence for fresh tracker entry for the vest.

```yml
type: float
default: 1.0
allowed: [0.0, 1.0]
```


### FallDetection

#### VPA_FALL_CLASSIFIER_MODEL_VARIANT

Sets the classifier model configuration.

```yml
type: string
default: Default
allowed:
    - Default
    - Hospital
    - Standard
```

## System

### Commons

#### VPA_IS_DECLARATIVE_SOURCE_FPS_ENABLED

The property that descirbies if application should enable its own FPS filtering mechanism. Be aware that in some wierd cases (like Milestone) this may cause problems and interrupt (and stop) flow of the frames in the pipeline.

```yml
type: string
default: yes
allowed: [yes, no]
```

#### VPA_SOURCE_FPS

**Note:** Only if `VPA_IS_DECLARATIVE_SOURCE_FPS_ENABLED=yes`

In case of use declarative FPS for the sources this value describes the desired framerate (maximal - can be set higher to the original stream framerate). It affects all the streams. 

```yml
type: float
default: 5.0
```

#### VPA_RTSP_DROP_FRAME_INTERVAL

The property which is passed to `nvurisrcbin` source element directly. It works only with GPU decoder. This property is set to the same value for all streams. In order to process all frames please set this to **0**.

```yml
type: int
default: 0
allowed: [0, 30]
```

#### VPA_RESET_SOURCE

Enabled means that in case of reconnection need the source element will be destroyed and new one will be created. Otherwise VPA will rely only on Deepstream component behaviour and will take no action in case of reconnection need. Its advised better to reset the source, becasuse it allows for fresh allocation of decoder resources.

```yml
type: string
default: yes
allowed: [yes, no]
```

#### VPA_RTP_TRANSPORT_PROTOCOL

The property which indicated (for all sources) which RTP transport protocol should be used. Its recommended to use `tcp-udp` in case of cameras that are in close range, and in local network. For cloud use cases this may need to be switch to `tcp-only`.

Be aware, that selecting `tcp-udp` does not guarantee to use udp protocol. If it fail to connect the tcp fallback will be checked and probably used.

```yml
type: string
default: tcp-udp
allowed:
    - tcp-udp
    - tcp-only
```

#### VPA_SINK_MODE

Seletcs application sink mode. For deployment with preview use: `JPEG_FILE`, othrewise 'NONE' and in development mode you can use for preview on sreen `SCREEN_TILED`.

```yml
type: string
default: NONE
allowed: 
    - NONE
    - JPEG_FILE
    - SCREEN_TILED
    - SCREEN_SEPARATED
```

#### VPA_JPEG_OUT_DIR

Path where to dump the output frames in case of selecting `JPEG_FILE` output mode.

```yml
type: string
default: /workspace/output
```

#### VPA_JPEG_OUT_RES

Output JPEG resolution: in format `<width>x<height>`

```yml
type: string
default: 1280x720
```

#### VPA_JPEG_OUT_QUALITY

The jpeg compression quality for output frames. 

```yml
type: int
default: 50
allowed: [0, 100]
```

#### VPA_OFFLINE_FRAME_NAME_DIGITS


#### VPA_DECODING_COMPUTE

Whether to use CPU stream decoding (**need to install additional nvidia plugins**) or use GPU accelerated decoing.

```yml
type: string
default: GPU
allowed: 
    - GPU
    - CPU
```

#### VPA_LOG_LEVEL

Logging only from VPA applications.

- 1: error
- 2: warn
- 3: info
- 4: debug
- 5: trace

```yml
type: int
default: 3
```

#### VPA_STARTUP_DELAY_SEC

The delay time on the application startup. In seconds. This is the time to do additional wait before sending 'INITIALIZED' message.

```yml
type: int
default: 3
```


#### VPA_PROMETHEUS_PORT

```yml
type: int
default: 9876
```

#### VPA_OFFLINE_FRAME_NAME_DIGITS
Decides how many digits are used to write a frame number name in an offline mode, e.g. in case of 6 digits frame number 1 is saved as "frame_000001". This way it determines max. number of frames to save | int: >=6, default: 6

```yml
type: int
default: 6
allowed: [6, ...]
```