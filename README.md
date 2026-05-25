# Planetary Simulator

An interactive 2D planetary simulator of celestial bodies moving under mutual gravitational attraction. The simulation advances using a discrete integrator and models interactions between stars, rocky planets, gas giants, and asteroids using Newtonian gravity.

## Features

- N-body gravitational simulation
- Real-time graphical visualization using Raylib
- Collision detection between celestial bodies
- Configurable initial conditions
- Control the simulation – pause, speed up (1×, 2×, 4×, 10×), zoom, pan, and follow a planet with the camera
- Add or delete planets – through an interactive side menu while the simulation runs
- Load different systems – from simple text files (CSV format)

## Dependencies

- **C compiler** 
-- **Raylib and dependencies** for graphics

### Install Dependencies

**Ubuntu / Debian (build Raylib from source):**
```bash
sudo apt update
sudo apt install build-essential -y
sudo apt install cmake -y
sudo apt install libgl1-mesa-dev libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libasound2-dev -y
git clone https://github.com/raysan5/raylib.git
cd raylib
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make
sudo make install
sudo ldconfig
```

### Test Install Dependencies. Position yourself in Planetary-simulator file using cd and Run this through the terminal. Expected pop up window with a surprise test if everything is intalled correctly (o7) have fun with our project <3


cat > test_Raylib.c << 'EOF'
#include "raylib.h"

int main() {
    const int screenWidth = 800;
    const int screenHeight = 450;
    InitWindow(screenWidth, screenHeight, "I hope you liked the surprise!");
    SetTargetFPS(60);  
    while (!WindowShouldClose()) {  
        BeginDrawing();
            ClearBackground(BLUE);
            DrawText("SURPRISE raylib is working!", 190, 200, 20, WHITE);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}
EOF
gcc test_Raylib.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -o test_Raylib
./test_Raylib
rm test_Raylib.c test_Raylib

## Usage 

```bash
make run                               # Run with the default solar system (planets.txt)
make runsolar
make run100                            # Run with a test of 100 bodies 
make profile                           # Profiling with a test of 100 bodies (stress test)
make run_custom FILE=my_planets.txt    # Run with your own planet file
```

## Data Format 
```
TYPES:Star,Rock Planet,Gas Giant,Asteroid
#
# Format: name, type, mass, radius, pos_x, pos_y, vel_x, vel_y
# Mass in kg, Radius in m, Position in m, Velocity in m/s
#
Sun,Star,1.989e30,6.96e8,0,0,0,0
Earth,Rock Planet,5.972e24,6.37e6,1.50e11,0,0,2.98e4
Mars,Rock Planet,6.39e23,3.39e6,2.28e11,0,0,2.41e4
```

## Controls

| Action | How to do it |
|--------|--------------|
| Pause / Resume | Press `Space` (when not typing) or click the play/pause button |
| Increase speed | Press `Right Arrow` or click the `2×`, `4×`, `10×` buttons |
| Decrease speed | Press `Left Arrow` or click the `1×`, `2×`, `4×` buttons |
| Zoom | Mouse wheel (scroll) |
| Pan | Click and drag on the simulation view |
| Follow a planet | Click a planet to follow it; click empty space to stop following |
| Add / Delete a planet | Use the interactive side menu |
| Stop simulation | Click `Stop Simulation` in the menu |

## Project Structure

| File | Description |
|------|-------------|
| `planet_simulation.c`             | Main simulation entry point |
| `general_functions.c`             | Core data structures and utilities |
| `collision_functions.c`           | Collision detection and handling |
| `motion_trajectory_functions.c`   | Trajectory and physics calculations |
| `graphic_functions.c`             | Rendering and visualization |
| `HUD.c`                           | Buttons, speed control, zoom, pan, the side menu |
| `loader_planet.c`                 | Reads the CSV file, loads planets and allowed types |

## Performance

For large numbers of bodies, the renderer now uses simple screen-space culling to skip drawing planets and trails that are off-screen which significantly reduces the per-frame draw cost.





