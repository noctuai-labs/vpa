# Application architecture

## Place in the entire system

![VPA placing in the system][vpa_place]


## Application simplified architecture

The diagram bellow shows the main VPA C++ application components.

![VPA simplified architecture][vpa_simplified]

* **Pipeline** - The GStreamer pipeline, the heart of the system. Pipeline is beeing created by license service asynchronously and its injected to the pipeline manager from outside.
* **StreamMonitor** - GStreamer by itself does not generate any callbacks on the stream status, whether stream is connected or lost connection. The stream monitor checks the last seen frames timestamp and based on those we detect the source state changes. **Warn:** One thing is important here, you can have "alive" connection as seen by the `nvurisrcbin` and its internal mechanism does not trigger reconnection, but the frames can be held on `nvstreammux` for some reason (for instance the delay is too big). The **StreamMonitor** prevents such behaviour.
* **ApplicationBroker** - Its single instance component of application broker. This is used for event based communication within the application, plugins and pipeline.
* **PipelineManager** - The component 
  * **SettingsManager** - The component that converts the analytic settings from the requests (those settings come for the "analytic" form) and translates them into plugin readable forms. This is the place where for instance: translation happens between
   ```c++
   struct PPEAnalyticSettings{  // settings within single strema
    float detectionConfidence;
    float hatConfidence;
    float vestConfidence;
    ...
   };
   ```
  into structures that are aplicable for detector plugin and PPEClassifier plugin.
  (pseudocodes)

  ```c++
  struct DetectorPluginSettings {   // settings for single stream for single plugin
    float detectionConfidence;
    ...
  };

  struct PPEPluginSettings {    // settings for single stream for PPE
    float hatConfidence;
    float vestConfidence;
    ...
  };
  ```
  * **StreamIDResovler** - Component that allows for translation between Gstreamer stream ID (which is based on inteegers and the stream ID depends on the sink pad in `nvstreammux` component) and the Noctuai system streamID (which for us is just stirngs).
* **PrometheusClient** - HTTP prometheus pull based client, based on a library implementation.

## How the messages are beeing passed to external Kafka

Fist, all the events are generated on the `ApplicationBroker`.
The ExternalBroker is a component that is connected to the `ApplicationBroker` and listenes only for events that should be passed to external broker.
The application message wrapping in the envelope structures happens in the `ExternalBroker`.

The same story happens from the other side. If external broker receives an interesting message it passes it to the `ApplicationBroker` component. The message deserialization is a part of the `ExternalBroker` because this is the place where knowledge about data exchange format should be kept.

## Where we produce pipeline output?

The application registers a probe callback in the pipleine. The probes are GStreamer mechanic that allow us to inspect the buffers flowing through the pipeline. 



[vpa_place]: ../images/vpa_in_the_system.jpg
[vpa_simplified]: ../images/app_simplified_architecture.jpg