import argparse
import csv
import os
import matplotlib.pyplot as plt

parser = argparse.ArgumentParser(description="Plot sampled peak process memory for RedStone Clock.")
parser.add_argument("csv_file", nargs="?", default="benchmark_memory.csv")
parser.add_argument("--output", default="benchmarks/plot_peak_memory.png")
args = parser.parse_args()

rows = []
with open(args.csv_file, newline="", encoding="utf-8") as file:
    rows = list(csv.DictReader(file))

sizes = sorted({int(row["events"]) for row in rows})
structures = sorted({row["structure"] for row in rows})

plt.figure()
for structure in structures:
    values = []
    present_sizes = []
    for size in sizes:
        match = next((row for row in rows if row["structure"] == structure and int(row["events"]) == size), None)
        if match:
            present_sizes.append(size)
            values.append(float(match["node_storage_estimate_mb"]))
    if values:
        plt.plot(present_sizes, values, marker="o", label=structure)

plt.xlabel("Number of events")
plt.ylabel("Estimated data-structure node storage (MB)")
plt.title("RedStone Clock — estimated node storage")
plt.legend()
plt.grid(True)
plt.tight_layout()
os.makedirs(os.path.dirname(args.output) or ".", exist_ok=True)
plt.savefig(args.output, dpi=180)
plt.close()
print("Memory plot saved to:", args.output)
