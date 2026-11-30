SET(PROJECT_NAME nct_kafka)

PROJECT(${PROJECT_NAME} VERSION ${PROJECT_VERSION} LANGUAGES CXX)

ADD_LIBRARY(${PROJECT_NAME}
        SHARED
        src/kafka_handler.cpp
        include/nct_kafka/kafka_handler.h
        include/nct_kafka/kafka_consumer.h
        include/nct_kafka/kafka_broker_connector.h
        src/kafka_broker_connector.cpp
        include/nct_kafka/kafka_settings.hpp
        src/kafka_settings.cpp
)

CPMAddPackage(
        NAME librdkafka
        GITHUB_REPOSITORY confluentinc/librdkafka
        GIT_TAG v1.9.2
        OPTIONS
        "RDKAFKA_BUILD_STATIC ON"
        "RDKAFKA_BUILD_EXAMPLES OFF"
        "RDKAFKA_BUILD_TESTS OFF"
)

TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ${librdkafka_SOURCE_DIR/src-cpp})

SET_TARGET_PROPERTIES(${PROJECT_NAME} PROPERTIES LINKER_LANGUAGE CXX)

TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC include/)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ../noctuai-communication/include/interfaces/)
TARGET_INCLUDE_DIRECTORIES(${PROJECT_NAME} PUBLIC ../noctuai-communication/include/data-structs/)

TARGET_LINK_LIBRARIES(${PROJECT_NAME} rdkafka++ rdkafka nct_core nct_settings)

INSTALL(TARGETS ${PROJECT_NAME}
        LIBRARY
        DESTINATION ${PROJECT_LIB_INSTALL_DIR})

INSTALL(FILES configuration/kafka.json
        DESTINATION ${PROJECT_LIB_CONFIG_INSTALL_DIR})

ADD_SUBDIRECTORY(tests)