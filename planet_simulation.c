#include "raylib.h"
#include <stdio.h>
#include <string.h>

#define SCREEN_WIDTH 1280
#define SCREEN_WIDTH 720
#define TOTAL_TIME 100.0f  //in seconds
#define TIME_STEP 0.1f     //in seconds

int main(void){
    //initialisation of planets through the HUD
    //drawing
    InitWindow(SCREEN_WIDTH,SCREEN_WIDTH, "Planetary Simulator");
    SetTargetFPS(60);

    update_planets(planets_tab, num_planets);

    float t = 0.0f;
    while (!WindowShouldClose() && t <= TOTAL_TIME) {
        acceleration(planets_tab, num_planets);
        velocity(planets_tab, num_planets, TIME_STEP);
        position(planets_tab, num_planets, TIME_STEP);
        BeginDrawing();
        ClearBackground(BLACK);
        draw_all_planets(planets_tab, num_planets);
        EndDrawing();
        t+= TIME_STEP;
    }

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        draw_all_planets(planets_tab, num_planets);
        DrawText("SIMULATION COMPLETE", SCREEN_WIDTH/2 - 100, SCREEN_HEIGHT/2, 20, GREEN);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}