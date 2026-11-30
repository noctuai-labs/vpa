# Analytic Block

![PipelineAnalyticsBlock][analytics_block]


## Concurrent processing

Because each element has its own queue the processing is done at plugins own threads. The plugins are running in parallel. For instance:
- Processing FireSmoke from time `t` and Detector from `t-1` is possible. Those tasks are able to run in parallel. This is guaranteed by the pipeline construction.

The queues in analytic flow are not dropping any buffers (the green ones on the diagram), if processing was started on a single buffer, then it will be finished.

The queue after tracker is leaky too, this is exception. Tracker has its own queue, we cannot control it in case if the flow buffers downstream the pipeline will be too slow many of those buffers will end up in tracker's insternal queue causing artifacts. So we drop the buffers to limit this problem.

## Artifacting

The decoding artifacts can be caused by pipeline running out of available buffers. Make sure, that `buffer_pool_size` property of source muxer is set to value greater than number of plugins that process batches (queues should be taken into consideration  too).

## Simulations of long running tasks

In order to simulate some task that runs a long time you can use `identity` plugin. Just set the `latency` property to a desired value and you are able to simulate for instance processing that single plugin takes 300ms.

This trick is useful when checking on artifacts. 


## Plugin internal flow

Internal flow of plugin:
![Plugin flow][plugin_flow]

The main work is done by the workload, this class has all the settings control, calls the preprocessing, 


<!-- End of content -->
[analytics_block]: ../../images/pipeline_analytics_block.jpg
[plugin_flow]: ../../images/pipeline_plugin_flow.jpg