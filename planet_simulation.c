#include "HUD.h"
#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "general_functions.h"
#include "motion_trajectory_functions.h"
#include "graphic_functions.h"
#include "utility_functions.h"

#define SCREEN_WIDTH 720
#define SCREEN_HEIGHT 720
#define TIME_STEP 86400.0f // 1 day in seconds
#define TOTAL_TIME 3.15e8f // 10 years in seconds

// Entry point: initializes the planet array and window, then runs the simulation loop which
// updates physics, renders planets with their trails, and handles speed-control UI buttons.
// The loop ends after TOTAL_TIME seconds of simulated time or when the window is closed.
int main(void){
    //initialisation of planets through the HUD
    char *names[] = {"Pingo", "Mingo", "Earth", "Mars"};
    char *types[] = {"Gas Giant", "Gas Giant", "Rock Planet", "Rock Planet"};
    double masses[] = {1e30, 8e29, 5e24, 6e23};
    double radii[] = {7e7, 6e7, 6e6, 3e6};
    double pos_x[] = {0, 3e11, -1.5e11, -2.3e11};
    double pos_y[] = {0, 0, 0, 0};
    double vel_x[] = {0, 0, 0, 0};
    double vel_y[] = {-8.9e3, 1.11e4, -2.1e4, -1.7e4};

    int num_planets = 4;
    struct planet *planets_tab = (struct planet*)malloc(num_planets * sizeof(struct planet));
    if (planets_tab == NULL) {
        printf("Error: Failed to allocate memory\n");
        return 1;
    }
    for (int i = 0; i < num_planets; i++) {
        strcpy(planets_tab[i].name, names[i]);
        strcpy(planets_tab[i].type, types[i]);
        planets_tab[i].mass = masses[i];
        planets_tab[i].radius = radii[i];
        planets_tab[i].position[0] = pos_x[i];
        planets_tab[i].position[1] = pos_y[i];
        planets_tab[i].velocity[0] = vel_x[i];
        planets_tab[i].velocity[1] = vel_y[i];
        planets_tab[i].acceleration[0] = 0;
        planets_tab[i].acceleration[1] = 0;
    }
    int sim_speed = 1;
    
    struct Button speed_1x = { {10, 110, 60, 30}, "1x", false };
    struct Button speed_2x = { {80, 110, 60, 30}, "2x", false };
    struct Button speed_4x = { {150, 110, 60, 30}, "4x", false };
    struct Button speed_10x = { {220, 110, 60, 30}, "10x", false };
    
    struct Vector2 mouse_pos;
    bool mouse_pressed = false;
    
    InitWindow(SCREEN_WIDTH,SCREEN_HEIGHT, "Planetary Simulator");
    SetTargetFPS(60);

    int frame_count = 0;
    update_planets(planets_tab, num_planets, frame_count);
    printf("Initial planet data:\n");   
    print_planets(planets_tab, num_planets);

    float t = 0.0f;
    int frame_count = 0;
    while (!WindowShouldClose() && t <= TOTAL_TIME) {
        for(int i = 0; i<sim_speed; i++){
                
        mouse_pos = GetMousePosition();
        mouse_pressed = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
        
        update_button(&speed_1x, mouse_pos);
        update_button(&speed_2x, mouse_pos);
        update_button(&speed_4x, mouse_pos);
        update_button(&speed_10x, mouse_pos);
        
        if (is_button_pressed(speed_1x, mouse_pos, mouse_pressed)) {
            sim_speed = 1;
            printf("Speed set to 1x\n");
        }
        if (is_button_pressed(speed_2x, mouse_pos, mouse_pressed)) {
            sim_speed = 2;
            printf("Speed set to 2x\n");
        }
        if (is_button_pressed(speed_4x, mouse_pos, mouse_pressed)) {
            sim_speed = 4;
            printf("Speed set to 4x\n");
        }
        if (is_button_pressed(speed_10x, mouse_pos, mouse_pressed)) {
            sim_speed = 10;
            printf("Speed set to 10x\n");
        }
        
        // Apply speed multiplier to time step
        // float effective_dt = TIME_STEP * sim_speed;
        
        acceleration(planets_tab, num_planets);
        velocity(planets_tab, num_planets, TIME_STEP);
        position(planets_tab, num_planets, TIME_STEP);
        update_trail(planets_tab, num_planets);
        
        
        BeginDrawing();
        ClearBackground(BLACK);
        draw_all_planets(planets_tab, num_planets, SCREEN_WIDTH, SCREEN_HEIGHT);
        
        DrawText(TextFormat("Time: %.2f years Frames: %d", t / (365.25f * 86400.0f), frame_count), 10, 10, 20, WHITE);
        DrawText(TextFormat("FPS: %d", GetFPS()), 10, 35, 20, WHITE);
        DrawText(TextFormat("Current Speed: %dx", sim_speed), 10, 60, 20, GREEN);
        
        DrawRectangleRec(speed_1x.rect, speed_1x.is_hovered ? DARKGRAY : GRAY);
        DrawRectangleLinesEx(speed_1x.rect, 2, (sim_speed == 1) ? GREEN : WHITE);
        DrawText(speed_1x.text, speed_1x.rect.x + 20, speed_1x.rect.y + 8, 20, WHITE);
        
        DrawRectangleRec(speed_2x.rect, speed_2x.is_hovered ? DARKGRAY : GRAY);
        DrawRectangleLinesEx(speed_2x.rect, 2, (sim_speed == 2) ? GREEN : WHITE);
        DrawText(speed_2x.text, speed_2x.rect.x + 20, speed_2x.rect.y + 8, 20, WHITE);
        
        DrawRectangleRec(speed_4x.rect, speed_4x.is_hovered ? DARKGRAY : GRAY);
        DrawRectangleLinesEx(speed_4x.rect, 2, (sim_speed == 4) ? GREEN : WHITE);
        DrawText(speed_4x.text, speed_4x.rect.x + 20, speed_4x.rect.y + 8, 20, WHITE);
        
        DrawRectangleRec(speed_10x.rect, speed_10x.is_hovered ? DARKGRAY : GRAY);
        DrawRectangleLinesEx(speed_10x.rect, 2, (sim_speed == 10) ? GREEN : WHITE);
        DrawText(speed_10x.text, speed_10x.rect.x + 13, speed_10x.rect.y + 8, 20, WHITE);
        
        t += TIME_STEP;

        if(i % sim_speed == 0){
        ClearBackground(BLACK);
        draw_all_planets(planets_tab, num_planets, SCREEN_WIDTH, SCREEN_HEIGHT);
        DrawText(TextFormat("Time: %.2f years", t / (365.25f * 86400.0f)), 10, 10, 20, WHITE);
        DrawText(TextFormat("FPS: %d", GetFPS()), 10, 35, 20, WHITE);
        DrawText("SIMULATION COMPLETE", SCREEN_WIDTH/2 - 100, SCREEN_HEIGHT/2, 20, GREEN);
        EndDrawing();
        frame_count++;
        }
    }
    }
    CloseWindow();    
    return 0;
}