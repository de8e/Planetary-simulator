# Planetary Simulator

An interactive 2D/3D simulator of celestial bodies moving under mutual gravitational attraction. Uses Euler's discretization to compute position and velocity of interacting bodies in discrete time steps. Models a simplified planetary system where stars, rocky planets, gas giants, and asteroids influence one another according to Newtonian gravity.

## Features

- N-body gravitational simulation
- Real-time graphical visualization (SDL2 or Raylib)
- Collision detection between celestial bodies
- Configurable initial conditions

## Dependencies

- **C compiler** 
- **Raylib and depencies** for graphics

### Install Dependencies

**Ubuntu/Debian:**  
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

## Usage #this option is not taken into account for now.

```bash
make run          
make test         
```

## Project Structure

| File | Description |
|------|-------------|
| `planet_simulation.c`             | Main simulation entry point |
| `general_functions.c`             | Core data structures and utilities |
| `collision_functions.c`           | Collision detection and handling |
| `motion_trajectory_functions.c`   | Trajectory and physics calculations |
| `graphic_functions.c`             | Rendering and visualization |
| `utility_functions.c`             | Testing and debugging|
| `test_xxxxxx.c`                   | Unit tests for xxxxxx functions |





