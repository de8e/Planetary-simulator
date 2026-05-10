#include "raylib.h"
#include <stdio.h>
#include <string.h>
#include "general_functions.h"
#include "motion_trajectory_functions.h"
#include "graphic_functions.h"
#include "utility_functions.h"


#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720
#define TOTAL_TIME 3.15e8f  //in seconds (~10 years)
#define TIME_STEP 86400.0f  //in seconds (1 day per frame)

  

int main(void){
    //initialisation of planets through the HUD
    struct planet planets_tab[10] = {
    {"Glugluglu",  "Gas Giant", 1e30, 7e7, {0,       0}, {0,  -8.9e3}, {0, 0}},
    {"Blorbax",    "Gas Giant", 8e29, 6e7, {3e11,    0}, {0,  1.11e4}, {0, 0}},
    {"Earth",      "Rock Planet", 5e24, 6e6, {-1.5e11, 0}, {0, -2.1e4}, {0, 0}},
    {"Mars",       "Rock Planet", 6e23, 3e6, {-2.3e11, 0}, {0, -1.7e4}, {0, 0}}

    };
    int num_planets = 4;
    //drawing
    InitWindow(SCREEN_WIDTH,SCREEN_HEIGHT, "Planetary Simulator");
    SetTargetFPS(60);

    update_planets(planets_tab, num_planets);
    printf("Initial planet data:\n");   
    print_planets(planets_tab, num_planets);

    float t = 0.0f;
    while (!WindowShouldClose() && t <= TOTAL_TIME) {
        acceleration(planets_tab, num_planets);
        velocity(planets_tab, num_planets, TIME_STEP);
        position(planets_tab, num_planets, TIME_STEP);
        update_trail(planets_tab, num_planets);
        BeginDrawing();
        ClearBackground(BLACK);
        draw_all_planets(planets_tab, num_planets, SCREEN_WIDTH, SCREEN_HEIGHT);
        DrawText(TextFormat("Time: %.2f years", t / (365.25f * 86400.0f)), 10, 10, 20, WHITE);
        DrawText(TextFormat("FPS: %d", GetFPS()), 10, 35, 20, WHITE);
        EndDrawing();
        t += TIME_STEP;
    }

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        draw_all_planets(planets_tab, num_planets, SCREEN_WIDTH, SCREEN_HEIGHT);
        DrawText(TextFormat("Time: %.2f years", t / (365.25f * 86400.0f)), 10, 10, 20, WHITE);
        DrawText(TextFormat("FPS: %d", GetFPS()), 10, 35, 20, WHITE);
        DrawText("SIMULATION COMPLETE", SCREEN_WIDTH/2 - 100, SCREEN_HEIGHT/2, 20, GREEN);
        EndDrawing();
    }
    CloseWindow();    
    return 0;
}