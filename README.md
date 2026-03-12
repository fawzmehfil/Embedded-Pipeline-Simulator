# Embedded-Style Data Pipeline Simulation

A small C++ project that simulates embedded-style data flow patterns commonly found in control systems and hardware-interfacing software.

## Features

- Fixed-capacity ring buffer
- Static memory allocation (no dynamic allocation in the buffer)
- Tick-based main loop
- Non-blocking producer/consumer simulation
- Diagnostic metrics:
  - produced samples
  - consumed samples
  - dropped samples
  - max buffer usage

## Why this project?

This project was built to model a simple bounded data pipeline in an embedded-style environment where:
- memory is constrained
- deterministic behavior matters
- systems often avoid unnecessary dynamic allocation
- components operate on periodic ticks

## Build

```bash
mkdir build
cd build
cmake ..
make