#! /bin/bash/python3

import argparse
import json
import os
import matplotlib.pyplot as plt
import csv

parser = argparse.ArgumentParser(
    prog="Readable benchmark model results creator",
    description="Create plots for different batch sizes and readable report"
)

parser.add_argument('raw_benchmark_results', help='Raw output from Googlebenchmark in JSON format')
parser.add_argument('config', help="Path to config JSON file")
parser.add_argument('output', help="Output directory for report")

args = parser.parse_args()

with open(args.raw_benchmark_results) as f:
    raw_benchmark = json.load(f)

with open(args.config) as f:
    config = json.load(f)

output_dir = args.output
if not os.path.exists(output_dir):
    os.makedirs(output_dir)


def process_data(type, output_name, title):
    ax = plt.figure().gca()
    plt.title(title)
    plt.xlabel("Batch size")
    plt.ylabel(f"Time [{config['time_unit']}]")
    plt.grid(True)

    ax.xaxis.get_major_locator().set_params(integer=True)

    header = []
    data = []
    for series_config in config[type]:
        name = series_config["name"]
        display_name = series_config["display_name"]
        header.append(display_name)

        benchmarks = [{"batch_size": int(b["name"][len(name) + 1:]), "real_time": b["real_time"]}
                      for b in raw_benchmark["benchmarks"] if b["name"].startswith(name)]
        x = [item["batch_size"] for item in benchmarks]
        y = [item["real_time"] for item in benchmarks]
        data.append(y)

        plt.plot(x, y, label=display_name)

    plt.legend()
    plt.savefig(os.path.join(output_dir, f"{output_name}.png"))

    with open(os.path.join(output_dir, f"{output_name}.csv"), 'w', encoding="UTF8") as f:
        csv_writer = csv.writer(f)
        csv_writer.writerow(header)
        transposed = list(map(list, zip(*data)))
        csv_writer.writerows(transposed)


process_data("model_instances", "model_instances", "Model instance benchmarks")
process_data("model_runners", "model_runners", "Model runners benchmarks")
