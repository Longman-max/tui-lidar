# High-Performance C++ LiDAR Visualizer

A zero-dependency C++ live UDP server built from scratch to process raw spatial data. Instead of relying on heavy frameworks like ROS or PCL, this engine uses raw POSIX sockets to ingest continuous binary LiDAR streams and pipes them directly to the GPU via **Rerun.io** for high-framerate 3D visualization.

It includes a Python hardware simulator that procedurally generates a 640k-point topographical map and blasts it over UDP, mimicking a real spinning LiDAR sensor to test throughput limits.

## Preview
<img src="assets/preview.png" alt="Rerun Point Cloud Visualization" width="800"/>

## Under the Hood

* **C++ Parser:** Reads standard ASCII `.pcd` files, pre-allocates contiguous memory for cache locality, and maps spatial coordinates to an elevation-based RGB colormap.
* **Terrain Generator:** A Python script utilizing 3-octave fractal noise and exponential math to procedurally generate a massive 3D topographical map.
* **Visualizer:** Integrates the `rerun_cpp` SDK to pipe the raw memory buffers directly to the GPU for smooth 3D rendering.

## The Stack

* **C++17** (Core parser and pipeline)
* **CMake** (Build system)
* **Python 3** (Procedural data generation)
* **Rerun.io** (3D viewport)

## Getting Started

### 1. Build the C++ Engine

You'll need `cmake` and a compiler that supports C++17. The build script automatically fetches the Rerun SDK.

```bash
mkdir build && cd build
cmake -G Ninja ..
ninja
```

### 2. Generate the Dataset

Before running the visualizer, generate the high-resolution terrain point cloud (this will create `data/terrain.pcd`).

```bash
# From the project root
python3 scripts/generate_terrain.py
```

### 3. Run the Live Visualizer

The project operates as a live UDP streaming server. You must start the C++ server and the Python hardware simulator.

First, start the C++ visualizer (the Rerun viewer will automatically open):

```bash
./build/tui_lidar_parser
```

In a separate terminal, start broadcasting the generated terrain over UDP:

```bash
python3 scripts/lidar_broadcaster.py
```

*Note: Once Rerun opens, navigate to the right sidebar, find **Point radius**, and set it to `0.1` to make the terrain look solid!*

## My Related Projects

* **[AEGiS SIM](https://github.com/Longman-max/Aegis-Sim.git)** — A defense-tech simulation of autonomous drones protecting an asset in a risk-mapped 3D environment.
