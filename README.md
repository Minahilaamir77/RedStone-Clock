
# RedStone Clock – Timed Event Scheduling

## About the Project
RedStone Clock is a Minecraft-inspired event scheduler. It schedules game events for future ticks and allows users to add, find, process, cancel and reschedule events.

The project compares three data structures to see how they perform with the same data.

## Data Structures
- **Unsorted Linked List:** Adds events quickly but takes longer to find the next event.
- **Sorted Linked List:** Keeps events in order, so the next event is always at the head.
- **AVL Tree:** Uses balancing to keep searching and insertion efficient.

## Project Structure
- `src/` – C++ source files
- `data/` – Event dataset
- `data_scripts/` – Dataset generator
- `benchmarks/` – Benchmark results and graphs
- `report/` – Technical report

## How to Run
Run this from the project folder:

```bat
run.bat
```

This compiles and starts the program. Make sure `data/redstone_events.csv` is available.

## Dataset
The project includes 100,000 synthetic Minecraft-related events.

To generate the dataset again:

```bash
python data_scripts/generate_dataset.py --count 100000 --seed 42 --output data/redstone_events.csv
```

## Benchmarking
The program compares all three structures using different dataset sizes:

500, 10,000, 25,000, 50,000 and 100,000 events.

It measures:
- Scheduling
- Finding the next event
- Processing events
- Cancellation
- Rescheduling

Results are saved in `benchmark_results.csv` and `benchmark_memory.csv`.

Python scripts are used to generate graphs from the benchmark results. They require Matplotlib:

```bash
python -m pip install matplotlib
```

## Time Complexity

| Operation | Unsorted | Sorted | AVL |
|---|---|---|---|
| Schedule | O(1) | O(n) | O(log n) |
| Find Next | O(n) | O(1) | O(log n) |
| Process Next | O(n) | O(1) | O(log n) |
| Cancel | O(n) | O(n) | O(n) |
| Reschedule | O(n) | O(n) | O(n) |

## Memory
The program records process peak memory and estimates the memory used by each structure's nodes.

The process peak is shared by the whole program, while node memory is calculated separately for each structure.

## Before Submission
- Run the final benchmarks.
- Update the results and graphs.
- Complete the technical report.
- Check GitHub commits and release tag.
- Prepare the final project ZIP.
