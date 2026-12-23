import csv
import argparse
import os
from collections import defaultdict
import matplotlib.pyplot as plt

parser = argparse.ArgumentParser(description="Plot RedStone Clock benchmark results.")
parser.add_argument("csv_file", nargs="?", default="benchmark_results.csv")
parser.add_argument("--output", default="plots")
args = parser.parse_args()
os.makedirs(os.path.dirname(args.output) or ".", exist_ok=True)

rows = []
with open(args.csv_file, newline="", encoding="utf-8") as file:
    for row in csv.DictReader(file):
        if row["activity"] != "mixed total":
            rows.append(row)

sizes = sorted({int(row["events"]) for row in rows})
structures = sorted({row["structure"] for row in rows})
activities = sorted({row["activity"] for row in rows})
lookup = {(row["activity"], row["structure"], int(row["events"])): float(row["time_us"]) / 1000 for row in rows}

for activity in activities:
    plt.figure()
    for structure in structures:
        values = [lookup[(activity, structure, n)] for n in sizes if (activity, structure, n) in lookup]
        present_sizes = [n for n in sizes if (activity, structure, n) in lookup]
        if values:
            plt.plot(present_sizes, values, marker="o", label=structure)
    plt.xlabel("Number of events")
    plt.ylabel("Average execution time (ms)")
    plt.title(activity.title())
    plt.legend()
    plt.grid(True)
    plt.tight_layout()
    safe_name = "".join(ch if ch.isalnum() else "_" for ch in activity.lower())
    plt.savefig(f"{args.output}_{safe_name}.png", dpi=180)
    plt.close()
print("Plots saved with prefix:", args.output)
