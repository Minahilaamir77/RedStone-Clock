import csv
import random
import argparse

NAMES = [
    "repeater pulse", "redstone torch toggle", "piston extend", "comparator update",
    "observer pulse", "dispenser fire", "dropper fire", "hopper transfer",
    "stone button press", "wooden button press", "water flow", "lava flow",
    "tnt fuse", "cook beef in furnace", "cook beef in smoker",
    "smelt iron in blast furnace", "brew potion", "eat food", "creeper fuse",
    "ender pearl cooldown"
]
DURATIONS = [2, 2, 2, 2, 2, 4, 4, 8, 20, 30, 5, 30, 80, 200, 100, 100, 400, 32, 30, 20]

def generate(amount, output, seed):
    rng = random.Random(seed)
    tick = 0
    with open(output, "w", newline="", encoding="utf-8") as file:
        writer = csv.writer(file)
        writer.writerow(["id", "tick", "duration", "sequence", "type", "x", "y", "z", "event_name"])
        for event_id in range(1, amount + 1):
            tick += rng.randint(1, 9)
            event_type = rng.randint(1, 20)
            writer.writerow([
                event_id, tick, DURATIONS[event_type - 1], event_id, event_type,
                rng.randrange(1000), rng.randrange(256), rng.randrange(1000),
                NAMES[event_type - 1]
            ])

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Generate a repeatable Minecraft-style event dataset.")
    parser.add_argument("--count", type=int, default=100000)
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--output", default="data/redstone_events.csv")
    args = parser.parse_args()
    generate(args.count, args.output, args.seed)
    print(f"Generated {args.count} events in {args.output} (seed={args.seed}).")
