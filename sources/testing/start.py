import argparse
import os
import json
import logging
from kafka import KafkaProducer

logging.basicConfig(level=logging.DEBUG)
parser = argparse.ArgumentParser(
    prog="Startup auto testing script"
)

parser.add_argument("app_id")
parser.add_argument("--messages", default="startup_messages")
kafka_servers = os.getenv("BOOTSTRAP_SERVERS_ENV")

args = parser.parse_args()

vpa_app_id = args.app_id
messages_dir = args.messages
logging.info(f"Connecting to Kafka Broker, bootstrap_servers = {kafka_servers}")
producer = KafkaProducer(bootstrap_servers=kafka_servers,
                         value_serializer=lambda v: json.dumps(v).encode('utf-8'),
                         key_serializer=lambda v: v.encode('utf-8'))

for filename in os.listdir(messages_dir):
    path = os.path.join(messages_dir, filename)
    with open(path, 'r') as file:
        message = json.load(file)
        message["message"]["payload"]["appID"] = vpa_app_id

        producer.send('VideoOutputControl', key=vpa_app_id, value=message)
        logging.info(f"Sending message from: {path}, message: {message}")

producer.flush()
