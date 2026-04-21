# Planetary Simulator

An interactive 2D/3D simulator of celestial bodies moving under mutual gravitational attraction. Uses Euler's discretization to compute position and velocity of interacting bodies in discrete time steps. Models a simplified planetary system where stars, rocky planets, gas giants, and asteroids influence one another according to Newtonian gravity.

## Features

- N-body gravitational simulation
- Real-time graphical visualization (SDL2 or Raylib)
- Collision detection between celestial bodies
- Configurable initial conditions

## Dependencies

- **C compiler** 
- **Raylib** for graphics

### Install Dependencies

**Ubuntu/Debian:**
```bash
sudo apt install libraylib-dev
```

**macOS (Homebrew):**
```bash
brew install raylib
```

## Building

```bash
make              # Build main simulator (planet_simulation.x)
make test         # Build and run test suite
make run          # Build and run the main simulator
make clean        # Remove object files
make realclean    # Remove all generated files
```

## Running

```bash
make run          # Build and run the main simulator
make test         # Build and run tests
```

## Project Structure

| File | Description |
|------|-------------|
| `planet_simulation.c` | Main simulation entry point |
| `general_functions.c` | Core data structures and utilities |
| `collision_functions.c` | Collision detection and handling |
| `motion_trajectory_functions.c` | Trajectory and physics calculations |
| `graphic_functions.c` | Rendering and visualization |
| `test_xxxxxx.c` | Unit tests for xxxxxx functions |





