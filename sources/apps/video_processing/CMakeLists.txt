SET(PROJECT_NAME video_processing_app)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

ADD_EXECUTABLE(
        ${PROJECT_NAME}
        src/main.cpp
        include/video_processing/configs/general.hpp
        include/video_processing/configs/source.hpp
        include/video_processing/configs/sink.hpp
        include/video_processing/gstreamer/pad.hpp
        include/video_processing/gstreamer/bin.hpp
        include/video_processing/gstreamer/element_factory.hpp
        include/video_processing/gstreamer/element.hpp
        include/video_processing/gstreamer/simple_element.hpp
        include/video_processing/gstreamer/element_linker.hpp
        include/video_processing/gstreamer/callbacks/callback_manager.hpp
        include/video_processing/gstreamer/callbacks/pad_added_callback.hpp
        include/video_processing/gstreamer/callbacks/buffer_proble_callback.hpp
        include/video_processing/gstreamer/blocks/analytics_block.hpp
        include/video_processing/gstreamer/blocks/source_block.hpp
        include/video_processing/gstreamer/blocks/common_plugins/tee.hpp
        include/video_processing/gstreamer/blocks/common_plugins/queue.hpp
        include/video_processing/gstreamer/blocks/common_plugins/nvvideoconvert.hpp
        include/video_processing/gstreamer/blocks/sink_block.hpp
        include/video_processing/gstreamer/blocks/components/analytical_module.hpp
        include/video_processing/gstreamer/blocks/components/source.hpp
        include/video_processing/gstreamer/blocks/components/stream_muxer.hpp
        include/video_processing/gstreamer/blocks/components/sink.hpp
        include/video_processing/gstreamer/gst_pipeline.hpp
        include/video_processing/communication/result_connector.hpp
        src/gstreamer/callbacks/callback_manager.cpp
        src/gstreamer/callbacks/pad_added_callback.cpp
        src/gstreamer/callbacks/buffer_probe_callback.cpp
        src/gstreamer/blocks/analytics_block.cpp
        include/video_processing/gstreamer/blocks/components/sources/nvstreammux.hpp
        include/video_processing/gstreamer/blocks/components/sources/decodebin.hpp
        include/video_processing/gstreamer/blocks/components/sources/nvurisrcbin.hpp
        include/video_processing/gstreamer/blocks/components/sources/rtsp_universal_src.hpp
        include/video_processing/gstreamer/blocks/components/sources/rtspsrc.hpp
        src/gstreamer/blocks/components/sources/plugins/nvstreammux.cpp
        include/video_processing/gstreamer/blocks/components/sinks/nvdsosd.hpp
        include/video_processing/gstreamer/blocks/components/sinks/nvmultistreamtiler.hpp
        src/gstreamer/gst_pipeline.cpp
        src/gstreamer/pad.cpp
        src/gstreamer/element_factory.cpp
        src/gstreamer/element.cpp
        src/gstreamer/simple_element.cpp
        src/gstreamer/element_linker.cpp
        include/video_processing/gstreamer/bus/event.hpp
        src/gstreamer/bus/event.cpp
        include/video_processing/gstreamer/bus/errors/domain.hpp
        src/gstreamer/bus/errors/domain.cpp
        include/video_processing/gstreamer/bus/errors/resource.hpp
        src/gstreamer/bus/errors/resource.cpp
        include/video_processing/gstreamer/bus/errors.hpp
        include/video_processing/gstreamer/bus/status_changed.hpp
        src/gstreamer/bus/status_changed.cpp
        include/video_processing/gstreamer/bus/message.hpp
        src/gstreamer/bus/message.cpp
        src/gstreamer/blocks/components/sources/source_block.cpp
        src/gstreamer/blocks/components/sources/plugins/rtsp_universal_src.cpp
        include/video_processing/gstreamer/bus/warning.hpp
        src/gstreamer/bus/warning.cpp
        include/video_processing/utils.hpp
        src/command_line_options.hpp
        include/video_processing/communication/heartbeat_sender.hpp
        include/video_processing/communication/poison_pill_handler.hpp
        src/communication/poison_pill_handler.cpp
        src/communication/logging.hpp
        src/communication/heartbeat_sender.cpp
        include/video_processing/communication/analytic_request_handler.hpp
        src/communication/analytic_request_handler.cpp
        include/video_processing/communication/telemetry_publisher.hpp
        src/communication/telemetry_publisher.cpp
        src/configs/source_json.cpp
        include/video_processing/gstreamer/blocks/components/sinks/fakesink.hpp
        include/video_processing/gstreamer/blocks/common_plugins/capsfilter.hpp
        include/video_processing/gstreamer/bus/progress_message.hpp
        src/gstreamer/bus/progress_message.cpp
        include/video_processing/gstreamer/blocks/components/sinks/filesinkbin.hpp
        include/video_processing/gstreamer/blocks/components/analytics/detector_plugin.hpp
        include/video_processing/gstreamer/blocks/components/analytics/wildfire_plugin.hpp
        include/video_processing/gstreamer/blocks/components/analytics/flareinspection_plugin.hpp
        include/video_processing/gstreamer/blocks/components/analytics/intruderdetection_plugin.hpp
        include/video_processing/gstreamer/blocks/components/analytics/tunnel_firesmoke_plugin.hpp
        src/gstreamer/blocks/sink_block.cpp
        include/video_processing/communication/video_output_control_handler.hpp
        include/video_processing/gstreamer/bus/qos_message.hpp
        include/video_processing/gstreamer/blocks/components/sinks/selector.hpp
        include/video_processing/gstreamer/blocks/common_plugins/identity.hpp
        include/video_processing/communication/batch_total_latency_handler.h
        src/communication/batch_total_latency_handler.cpp
        include/video_processing/communication/analytic_control_handler.hpp
        src/communication/analytic_control_handler.cpp
        include/video_processing/pipeline_starter.hpp
        src/pipeline_starter.cpp
)

NOCTUAI_ADD_LIBFMT(${PROJECT_NAME})
NOCTUAI_ADD_CUDA(${PROJECT_NAME})
NOCTUAI_ADD_DEEPSTREAM(${PROJECT_NAME} nvbufsurface nvds_meta nvdsgst_meta)
NOCTUAI_ADD_BOOST(${PROJECT_NAME} boost_program_options)

TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PRIVATE include)

TARGET_LINK_LIBRARIES(${PROJECT_NAME} nct_deepstream nct_gstreamer nct_kafka nct_settings nct_administration nct_communication nct_observability)
TARGET_LINK_LIBRARIES(${PROJECT_NAME} ${GST_LIBRARIES})

INSTALL(TARGETS ${PROJECT_NAME}
        DESTINATION ${PROJECT_BIN_INSTALL_DIR})

INSTALL(FILES
        configuration/tracker.yml
        DESTINATION ${PROJECT_PLUGIN_CONFIG_INSTALL_DIR})