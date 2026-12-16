# Redstone Clock

In Minecraft, something has to decide what happens next: when crops grow, furnaces finish and night falls. I'm building three versions of that clock in C++ and racing them to see which one keeps up and which one breaks.

This is my Data Structures semester project (Fall 2026).

## What's the problem?

A game world has lots of timed events. Some get cancelled or rescheduled, and the game always needs to know which one is next. How fast that happens depends on the data structure behind it.

## The three contestants

1. Unsorted singly linked list
2. Sorted singly linked list
3. AVL tree

All three are written from scratch.

## What I'll measure

- Insert, find next, process next, cancel and reschedule
- Execution time (ms) and peak memory (MB)
- Tested on 50,000+ made-up events

## Project folders

- `src/` : the C++ code
- `data_scripts/` : makes the event data
- `benchmarks/` : timing code and results
- `report/` : the final report

## How to run it

Coming soon.

## Results

Coming soon.

## Progress

- [x] Project set up
- [ ] Event struct
- [ ] Unsorted linked list
- [ ] Sorted linked list
- [ ] AVL tree
- [ ] Data generator
- [ ] Benchmarks
- [ ] Report

## About me

Minahil, Institute of Space Technology (IST)
Reg. No: <your reg number> | Section: <your section>
