# Matrix

An N-body gravitational physics simulation with real-time 3D visualization. This was a college physics project exploring particle dynamics, galaxy formation, and gravitational interactions.

## Overview

Matrix simulates large-scale N-body particle systems under gravitational (and optionally electromagnetic) forces. It models galactic structure with halo, bulge, and disk components, and renders the simulation in real-time using SDL.

Features:

- N-body gravitational simulation (~114k particles)
- Galaxy model with configurable halo, bulge, and disk parameters
- Multi-threaded physics engine (pthreads)
- Optional OpenCL GPU acceleration for physics computation
- Real-time 3D rendering with interactive camera controls
- Configurable physics parameters (mass, charge, timestep, etc.)
- Frame dumping for offline rendering

## Building

### Dependencies

- SDL 1.2, SDL_gfx, SDL_image
- pthreads
- OpenCL (optional, for GPU-accelerated physics)
- clang or gcc

### Compile

```sh
cd matrix
make
```

Build options (set in Makefile or via environment):

- `OPENCL=1` - Enable OpenCL GPU physics (default: on)
- `CLANG=1` - Use clang instead of gcc (default: on)
- `DEBUG=1` - Debug build with symbols

### Viewer

A separate viewer tool for replaying simulation data:

```sh
cd matrix_view
make
```

## Controls

| Key | Action |
|---|---|
| Arrow keys | Rotate camera |
| Page Up/Down | Move camera forward/backward |
| Ctrl / Space | Move camera up/down |
| `=` / `-` | Increase / decrease fly speed |
| `]` / `[` | Increase / decrease physics speed |
| `r` | Reset all velocities |
| `j` | Jolt particles (random velocity perturbation) |
| `s` | Dump simulation state |

## Configuration

Physics parameters are defined in `matrix/defines.h`:

- `NUM_PARTICLES` - Number of simulated particles
- `PARTICLE_MASS`, `PARTICLE_RADIUS`, `PARTICLE_CHARGE` - Particle properties
- `PARTICLE_SPREAD` - Initial distribution radius
- `GFORCE_ENABLED` - Enable gravitational force
- `EFORCE_ENABLED` - Enable electromagnetic force
- `GALAXY_ENABLED` - Enable galaxy model (halo + bulge)
- `PHYSICS_STEP` - Simulation timestep
- `NUM_THREADS` - Worker thread count

## Project Structure

```
matrix/          - Simulation engine (C++)
  main.cpp       - Entry point and main loop
  matrix.h/cpp   - Entity management
  physics.h/cpp  - Force calculations and threading
  physics.cl     - OpenCL physics kernel
  video.h/cpp    - SDL rendering
  viewspace.h/cpp - Camera and 3D projection
  thread.h/cpp   - Thread pool
  defines.h      - Configuration parameters

matrix_view/     - Data file viewer (C)
  main.c         - Entry point
  sdl_view.h/c   - SDL rendering
  matrix_file.h/c - Simulation data file I/O
  renderer.h/c   - Rendering utilities
```
