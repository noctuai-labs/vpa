it <!-- TOC -->

- [VPA (Video Processing Application)](#vpa-video-processing-application)
    - [Integration channels](#integration-channels)
        - [Envelope](#envelope)
        - [Outgoing channels:](#outgoing-channels)
            - [Heartbeat message:](#heartbeat-message)
            - [Startup message](#startup-message)
            - [StreamStatus message:](#streamstatus-message)
            - [Telemetry message:](#telemetry-message)
            - [Performance message:](#performance-message)
        - [Incoming channels:](#incoming-channels)
            - [PoisonPill message:](#poisonpill-message)
            - [Analytics message:](#analytics-message)
                - [Start](#start)
                - [Stop](#stop)
        - [Things that are subject to change:](#things-that-are-subject-to-change)

<!-- TOC -->

# VPA (Video Processing Application)

This is the app, which runs AI Analytics on the given video streams.

## Configutation

The app can be configured through the environmental variables

| Name                              | Default Value (if not present) | Comment                                                                                                                            |
|-----------------------------------|--------------------------------|------------------------------------------------------------------------------------------------------------------------------------|
| BOOTSTRAP_SERVERS_ENV             | 192.172.20.5:9092              | Kafka servers connection string                                                                                                    |
| CONNECTION_LOST_TIMEOUT_MS        | 5000                           | 5s                                                                                                                                 |
| NOT_FOUND_TIMEOUT_MS              | 15000                          | 15s                                                                                                                                |
| RTSP_LATENCY_MS                   | 500                            | 500ms                                                                                                                              |
| MAX_CONCURRENT_STREAMS            | 40                             |                                                                                                                                    |
| HEARTBEAT_INTERVAL_MS             | 1000                           | 1s                                                                                                                                 |
| TOPIC_HEARTBEAT                   | Heartbeat                      |                                                                                                                                    |
| TOPIC_STREAM_STATUS               | StreamStatus                   |                                                                                                                                    |
| TOPIC_ANALYTIC                    | Analytic                       |                                                                                                                                    |
| TOPIC_TELEMETRY                   | Telemetry                      |                                                                                                                                    |
| TOPIC_POISON_PILL                 | PoisonPill                     |                                                                                                                                    |
| TOPIC_STARTUP                     | Startup                        |                                                                                                                                    |
| TOPIC_PERFORMANCE                 | Performance                    |                                                                                                                                    |
| VPA_MUXER_MAX_LATENCY_NS          | 400000000                      | (400ms) Max latency of the buffer in the batch                                                                                     |
| VPA_MUXER_MAX_BUFFERS             | 20                             | Number of buffers in pool for muxer                                                                                                |
| VPA_MUXER_PUSH_TIMEOUT_US         | 100000                         | (100ms) Muxer timeout before pushing out the buffes - even if batch was not fully loaded.                                          |
| VPA_NVVIDEOCONVERT_MAX_BUFFERS    | 4                              | Number of buffers in pool for converter                                                                                            |
| VPA_STREAM_SUPERVISOR_INTERVAL_MS | 2500                           | (2.5s) The interval of running stream supervisor task (in which states of the streams are updated - ex. connection lost detection. |
| VPA_LOG_LEVEL                     | 3                              | 0- critical, 1-error, 2-warn, 3-info (DEFAULT), 4-debug, 5-verbose                                                                 |

Additional useful env settings (debug only):

| Name                   | Default value | Comment                                                                                                                                                   |
|------------------------|---------------|-----------------------------------------------------------------------------------------------------------------------------------------------------------|
| GST_DEBUG              | 0             | GStreamer logging level: 0 - none, 1 - error, 2 - warn, 3-info, 4-debug                                                                                   |
| GST_DEBUG_DUMP_DOT_DIR |               | If present, then after every source change under location specified in this var, the .dot file will be generated with current pipeline structure. Useful. |

## Capturing core dumps running under Docker environment

On your **HOST** system:

1. Check the location of the coredumps:

```shell
cat /proc/sys/kernel/core_pattern
```

It will be probably something like `|/usr/share/apport/apport -p%p -s%s -c%c -d%d -P%P -u%u -g%g -- %E` (I have no idea
why there is `|` character at the front).

You should change the location **ON HOST**, by executing:

```shell
sudo sysctl -w kernel.core_pattern='/tmp/core/core_%e.%p'
```

2. Check your `ulimit -a`

If under `core file size` it says 0, like here:

```shell
pkaczmarczyk@gdy-k8s-node07-nvidia:~$ ulimit -a
real-time non-blocking time  (microseconds, -R) unlimited
core file size              (blocks, -c) 0
data seg size               (kbytes, -d) unlimited
scheduling priority                 (-e) 0
file size                   (blocks, -f) unlimited
pending signals                     (-i) 127248
max locked memory           (kbytes, -l) 4093304
max memory size             (kbytes, -m) unlimited
open files                          (-n) 1024
pipe size                (512 bytes, -p) 8
POSIX message queues         (bytes, -q) 819200
real-time priority                  (-r) 0
stack size                  (kbytes, -s) 8192
cpu time                   (seconds, -t) unlimited
max user processes                  (-u) 127248
virtual memory              (kbytes, -v) unlimited
file locks                          (-x) unlimited
```

You should execute `ulimit -c unlimited`, then you will have something like:

```shell
pkaczmarczyk@gdy-k8s-node07-nvidia:~$ ulimit -c unlimited
pkaczmarczyk@gdy-k8s-node07-nvidia:~$ ulimit -a
real-time non-blocking time  (microseconds, -R) unlimited
core file size              (blocks, -c) unlimited
data seg size               (kbytes, -d) unlimited
scheduling priority                 (-e) 0
file size                   (blocks, -f) unlimited
pending signals                     (-i) 127248
max locked memory           (kbytes, -l) 4093304
max memory size             (kbytes, -m) unlimited
open files                          (-n) 1024
pipe size                (512 bytes, -p) 8
POSIX message queues         (bytes, -q) 819200
real-time priority                  (-r) 0
stack size                  (kbytes, -s) 8192
cpu time                   (seconds, -t) unlimited
max user processes                  (-u) 127248
virtual memory              (kbytes, -v) unlimited
file locks                          (-x) unlimited
```

3. Now, run your docker container - mount some storage under `/tmp/core` to keep coredumps

## Integration channels

All the messages are in JSON format with common envelope structure.

### Envelope

```json
{
  "message": {
    "payload": {},
    "system": "VPA",
    "timestamp": "2022-09-14T19:47:47.163+00:00"
  }
}
```

The envelope contains common data which is used in the whole communication process.
It will be further extended - for instance by the `singature` or `uuid` fields.

### Outgoing channels:

#### Heartbeat message:

Message published with constant interval. Indicating that app is alive. In message there is information about which
streams are `REGISTERED` in the app. **Note:** registered stream does not mean, the app is successfully connected :)

**topic:** Heartbeat

**key:** AppID

```json
{
  "message": {
    "payload": {
      "appID": "cd00b1fe-352f-4190-93ce-0cee3957b2a8",
      "streams": {
        "f3b2e3ee-335f-11ed-a261-0242ac120002": [
          "FireSmokeSettings"
        ],
        "f3b2e68c-335f-11ed-a261-0242ac120002": [
          "FireSmokeSettings"
        ],
        "f3b2e93e-335f-11ed-a261-0242ac120002": [
          "FireSmokeSettings"
        ],
        "f3b2eb6e-335f-11ed-a261-0242ac120002": [
          "FireSmokeSettings"
        ]
      }
    },
    "system": "VPA",
    "timestamp": "2022-09-14T19:47:47.163+00:00"
  }
}
```

#### Startup message

Message published with on VPA startup. VPA is broadcasting its presence.

**topic:** Startup

**key:** AppID

```json
{
  "message": {
    "payload": {
      "analytics": [
        "FireSmokeSettings"
      ],
      "appID": "cd00b1fe-352f-4190-93ce-0cee3957b2a8",
      "compute": "gpu",
      "maxStreams": 4,
      "state": "INITIALIZING"
    },
    "system": "VPA",
    "timestamp": "2022-09-14T19:47:47.163+00:00"
  }
}
```

```json
{
  "message": {
    "payload": {
      "analytics": [
        "FireSmokeSettings"
      ],
      "appID": "cd00b1fe-352f-4190-93ce-0cee3957b2a8",
      "compute": "gpu",
      "maxStreams": 4,
      "state": "READY"
    },
    "system": "VPA",
    "timestamp": "2022-09-14T19:47:47.163+00:00"
  }
}
```

Possible states: `INITIALIZING`, `READY`

Ready event is published only if all the analytic plugins had been successfully raised.
**Note** this in case of first run on the new environment (no cache available yet) can take a significant amount of
time.

Application in `INITIALIZING` state will remove every attempt to enable stream -> after NOT_FOUND timeout.

#### StreamStatus message:

Message published with on stream status change.

**topic:** StreamStatus

**key:** StreamID

Normal flow of healthy stream:

```json
{
  "message": {
    "payload": {
      "status": "QUEUED",
      "streamID": "f3b2e3ee-335f-11ed-a261-0242ac120002",
      "appID": "cd00b1fe-352f-4190-93ce-0cee3957b2a8"
    },
    "system": "VPA",
    "timestamp": "2022-09-14T19:47:47.163+00:00"
  }
}
```

```json
{
  "message": {
    "payload": {
      "status": "CONNECTING",
      "streamID": "f3b2e3ee-335f-11ed-a261-0242ac120002",
      "appID": "cd00b1fe-352f-4190-93ce-0cee3957b2a8"
    },
    "system": "VPA",
    "timestamp": "2022-09-14T19:47:47.163+00:00"
  }
}
```

```json
{
  "message": {
    "payload": {
      "status": "CONNECTED",
      "streamID": "f3b2e3ee-335f-11ed-a261-0242ac120002",
      "appID": "cd00b1fe-352f-4190-93ce-0cee3957b2a8"
    },
    "system": "VPA",
    "timestamp": "2022-09-14T19:47:47.163+00:00"
  }
}
```

Request to remove the stream

```json
{
  "message": {
    "payload": {
      "status": "REMOVED",
      "streamID": "f3b2e3ee-335f-11ed-a261-0242ac120002"
    },
    "system": "VPA",
    "timestamp": "2022-09-14T19:47:47.163+00:00"
  }
}
```

Possible stream statuses:

| Enum val                     | Meaning                                                    |
|------------------------------|------------------------------------------------------------|
| `QUEUED`                     | Stream was registered to begin connecting procedure.       |
| `CONNECTING`                 |                                                            |
| `CONNECTED`                  |                                                            |
| `NOT_FOUND`                  |                                                            |
| `INVALID_CREDENTIALS`        |                                                            |
| `REMOVED`                    |                                                            |
| `CONNECTION_LOST`            |                                                            |
| `REFUSED_OVER_LIMIT`         | Maximum number of streams has been reached.                |
| `REFUSED_ALREADY_REGISTERED` | Stream with the same ID already exists in the application. |

#### Telemetry message:

**topic:** Telemetry

**key:** StreamID

Messages generated periodically for every stream.
Carries information about current stream inferred state.

```json
{
  "message": {
    "payload": {
      "analytics": {
        "firesmoke": {
          "value": {
            "fireConfidence": 0.028383983299136162,
            "fireStatus": "NOT_DETECTED",
            "smokeConfidence": 0.02853630855679512,
            "smokeStatus": "NOT_DETECTED"
          },
          "settings": {
            "fireThreshold": "LOW",
            "smokeThreshold": "VERY_HIGH"
          }
        }
      },
      "streamID": "f3b2e3ee-335f-11ed-a261-0242ac120002",
      "appID": "cd00b1fe-352f-4190-93ce-0cee3957b2a8",
      "timestamp": "2022-09-14T19:47:47.163+00:00"
    },
    "system": "VPA",
    "timestamp": "2022-09-14T19:47:47.547+00:00"
  }
}
```

#### Performance message:

Message payload is flexible, each performance message can contain different set of performance metrics.
Each value under `timings` is given in milliseconds with fraction.

Report contains the `batchSize` and measurement tag (`name` field). `Timings` is a map of measurement tags to time took
in milliseconds.

```json
{
  "message": {
    "payload": {
      "appID": "2580991c-caa5-44b6-a98d-80c16d61a7ff",
      "report": {
        "batchSize": 3,
        "name": "FireSmokeSettings",
        "timings": {
          "1stStepFireSmoke_Inference": 2.005000114440918,
          "1stStepFireSmoke_Preprocess": 0.1080000028014183,
          "1stStepFireSmoke_ToCPUSync": 0.3190000057220459,
          "1stStepFireSmoke_ToGPUSync": 0.057999998331069946,
          "1stStepFireSmoke_Total": 2.5230000019073486,
          "FirstInferenceStep": 2.617000102996826,
          "ReadingFrames": 1.4010000228881836,
          "SecondInferenceStep": 0.04100000113248825,
          "Total": 4.116000175476074
        }
      }
    },
    "system": "VPA",
    "timestamp": "2022-10-17T07:53:17.055+00:00"
  }
}
```

### Incoming channels:

#### PoisonPill message:

Message published with on stream status change.

**topic:** PoisonPill

**key:** AppID

Application is listening on the request to kill itself.

```json
{
  "message": {
    "payload": {
      "appID": "cd00b1fe-352f-4190-93ce-0cee3957b2a8"
    },
    "system": "Backend",
    "timestamp": "2022-09-14T19:47:47.163+00:00"
  }
}
```

If given VPA would consume such message, then it will exit (not really graceful way of leaving this world, but... it is
what it is).

#### Analytics message:

**topic:** Analytic

**key:** StreamID

Controls the behaviour of the analytics on the stream.
Messages are on the same topic, just to ensure correct order of processing and avoid potential race conditions.

There are 2 types of messages:

`START`,
`STOP`

Update message will come up later :)

##### Start

```json
{
  "message": {
    "timestamp": "2022-09-14T19:47:47.163+00:00",
    "system": "Backend",
    "payload": {
      "action": "START",
      "streamID": "8523df86-2dbb-11ed-a261-0242ac120002",
      "appID": "aecdd78a-2873-11ed-a261-0242ac120002",
      "stream": {
        "uri": "rtsp://192.168.0.1",
        "username": "username",
        "password": "p@ssword"
      },
      "analytics": [
        "FireSmokeSettings"
      ],
      "analytics_settings": {
        "FireSmokeSettings": {
          "fireThreshold": "LOW",
          "smokeThreshold": "VERY_HIGH"
        }
      }
    }
  }
}
```

##### Stop

```json
{
  "message": {
    "timestamp": "2022-09-14T19:47:47.163+00:00",
    "system": "Backend",
    "payload": {
      "action": "STOP",
      "appID": "aecdd78a-2873-11ed-a261-0242ac120002",
      "streamID": "8523df86-2dbb-11ed-a261-0242ac120002",
      "analytics": [
        "FireSmokeSettings"
      ]
    }
  }
}
```

### Things that are subject to change:

Currently none.

## License

Project code is available under [AGPL-3.0-only](../../../LICENSE). A separate Enterprise license is available for proprietary use of our code.
