#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "HUD.h"
#include "raylib.h"
#include "general_functions.h"
#include "motion_trajectory_functions.h"
#include "graphic_functions.h"
#include "utility_functions.h"

/*
{"Mingo",  "Gas Giant", 8e29, 6e7, {3e11,    0}, {0,  1.11e4}, {0, 0}},
    {"Earth",  "Rock Planet", 5e24, 6e6, {-1.5e11, 0}, {0, -2.1e4}, {0, 0}},
    {"Mars",   "Rock Planet", 6e23, 3e6, {-2.3e11, 0}, {0, -1.7e4}, {0, 0}},
    {"Sidna sghir", "Asteroid", 1e20, 1e5, {0, 2e11}, {-2e4, 0}, {0, 0}},
    {"Lmalik", "Star", 2e30, 7e8, {0, 0}, {0, 0}, {0, 0}}
char *names[] = {"Pingo", "Mingo", "Earth", "Mars", "Sidna"};
    char *types[] = {"Gas Giant", "Gas Giant", "Rock Planet", "Rock Planet", "Star"};
    double masses[] = {8e29, 5e24, 6e23, 1e20, 2e31};
    double radii[] = {7e7, 6e6, 3e6, 1e5, 7e8};
    double pos_x[] = {3e11, -1.5e11, -2.3e11, 0, 0};
    double pos_y[] = {0, 0, 0, 2e11, 0};
    double vel_x[] = {0, 0, 0, 0, 0};
    double vel_y[] = {1.11e4, -2.1e4, -1.7e4, 0, 0};
*/

int main(void){
    //initialisation of planets through the HUD
    char *names[] = {"Pingo", "Mingo", "Earth"};
    char *types[] = {"Gas Giant", "Gas Giant", "Star"};
    double masses[] = {1e30, 8e29, 5e30}; 
    double radii[] = {7e7, 6e6, 3e8};
    double pos_x[] = {0, 3e11, -1.5e11};
    double pos_y[] = {0, 0, 0};
    double vel_x[] = {0, 0, 0};
    double vel_y[] = {0, 1.11e4, -2.1e4};
    

    int num_planets = 3;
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
        planets_tab[i].position.x = pos_x[i];
        planets_tab[i].position.y = pos_y[i];
        planets_tab[i].velocity.x = vel_x[i];
        planets_tab[i].velocity.y = vel_y[i];
        planets_tab[i].acceleration.x = 0;
        planets_tab[i].acceleration.y = 0;
    }
    
    Camera2D camera = { 0 };
    static Vector2 mousePrevPos = { 0 };
    camera.zoom = 1.0f;  
    camera.target = World_center(planets_tab, num_planets);
    printf("Initial world center: (%.2f, %.2f)\n", camera.target.x, camera.target.y);
    camera.offset = (Vector2){ GetScreenWidth() / 2, GetScreenHeight() / 2 }; 
    camera.rotation = 0.0f;

    struct Button pause = { {10, 110, 60, 30}, "| |", false };
    struct Button speed_1x = { {70, 110, 60, 30}, "1x", false };
    struct Button speed_2x = { {130, 110, 60, 30}, "2x", false };
    struct Button speed_4x = { {190, 110, 60, 30}, "4x", false };
    struct Button speed_10x = { {250, 110, 60, 30}, "10x", false };
    
    struct Vector2 mouse_pos;
    bool mouse_pressed = false;
    
    InitWindow(SCREEN_WIDTH,SCREEN_HEIGHT, "Planetary Simulator");
    SetTargetFPS(140);

    int frame_count = 0;
    float t = 0.0f;
    int sim_speed = 1;
    int last_speed = 1;


    while (!WindowShouldClose() && t <= TOTAL_TIME && num_planets > 0) {
        
        mouse_pos = GetMousePosition();
        mouse_pressed = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);

        //pause through space bar
        if (IsKeyPressed(KEY_SPACE)) {
            if (sim_speed == 0) {
                // Unpause - restore last speed
                sim_speed = last_speed;
                printf("Resumed at %dx speed\n", sim_speed);
            } else {
                // Pause - remember current speed
                last_speed = sim_speed;
                sim_speed = 0;
                printf("Simulation paused (space bar)\n");
            }
        }
        if (IsKeyPressed(KEY_RIGHT)) {
            if(sim_speed == 0) {
                sim_speed = 1;
            }
            else if (sim_speed == 1) {
                sim_speed = 2;
            }
            else if (sim_speed == 2) {
                sim_speed = 4;
            }
            else if (sim_speed == 4) {
                sim_speed = 10;
            }
            printf("Speed set to %dx (right arrow)\n", sim_speed);
        }
        if (IsKeyPressed(KEY_LEFT)) {
            if(sim_speed == 10) {
                sim_speed = 4;
            }
            else if (sim_speed == 4) {
                sim_speed = 2;
            }
            else if (sim_speed == 2) {
                sim_speed = 1;
            }
            else if (sim_speed == 1) {
                sim_speed = 0;
            }
            printf("Speed set to %dx (left arrow)\n", sim_speed);
        }


        update_button(&pause, mouse_pos);
        update_button(&speed_1x, mouse_pos);
        update_button(&speed_2x, mouse_pos);
        update_button(&speed_4x, mouse_pos);
        update_button(&speed_10x, mouse_pos);
        
        if (is_button_pressed(pause, mouse_pos, mouse_pressed)) {
            sim_speed = 0;
            printf("Simulation paused\n");
        }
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
        if (sim_speed != 0) {
            for (int step = 0; step < sim_speed; step++) {
            update_planets(&planets_tab, &num_planets, frame_count);
            acceleration(planets_tab, num_planets);
            velocity(planets_tab, num_planets, TIME_STEP);
            position(planets_tab, num_planets, TIME_STEP);
            update_trail(planets_tab, num_planets);
            t += TIME_STEP;
            }
        }
        frame_count++;

        float wheel = GetMouseWheelMove();
        if (wheel != 0) {
            camera.zoom += wheel * 0.1f;  
            if (camera.zoom < 0.1f) camera.zoom = 0.1f;  
            if (camera.zoom > 10.0f) camera.zoom = 10.0f;  
        }
        
        
        Vector2 mouseCurrentPos = GetMousePosition();

        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {  
            Vector2 delta = { 
                mouseCurrentPos.x - mousePrevPos.x, 
                mouseCurrentPos.y - mousePrevPos.y 
            };
            camera.target.x -= delta.x / camera.zoom;
            camera.target.y -= delta.y / camera.zoom;
        }
        mousePrevPos = mouseCurrentPos;

        BeginDrawing();
        ClearBackground(BLACK);
        BeginMode2D(camera);
        draw_all_planets(planets_tab, num_planets);
        EndMode2D();

        DrawText(TextFormat("Time: %.2f years", t / (365.25f * 86400.0f)), 10, 10, 20, WHITE);
        DrawText(TextFormat("FPS: %d", GetFPS()), 10, 35, 20, WHITE);
        if (sim_speed == 0) {
            DrawText("PAUSED", 10, 60, 20, RED);
        }
        else {
            DrawText(TextFormat("Current Speed: %dx", sim_speed), 10, 60, 20, GREEN);
        }
        DrawRectangleRec(pause.rect, pause.is_hovered ? DARKGRAY : GRAY);
        DrawRectangleLinesEx(pause.rect, 2, (sim_speed == 0) ? GREEN : WHITE);
        DrawText(pause.text, pause.rect.x + 20, pause.rect.y + 8, 20, WHITE);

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
        
        EndDrawing();
    }


    while (!WindowShouldClose()) {

        Vector2 mouseCurrentPos = GetMousePosition();
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {  
            Vector2 delta = { 
                mouseCurrentPos.x - mousePrevPos.x, 
                mouseCurrentPos.y - mousePrevPos.y 
            };
            camera.target.x -= delta.x / camera.zoom;
            camera.target.y -= delta.y / camera.zoom;
        }
        mousePrevPos = mouseCurrentPos;

        BeginDrawing();
        ClearBackground(BLACK);
        BeginMode2D(camera);
        draw_all_planets(planets_tab, num_planets);
        EndMode2D();
        DrawText(TextFormat("Time: %.2f years", t / (365.25f * 86400.0f)), 10, 10, 20, WHITE);
        DrawText(TextFormat("FPS: %d", GetFPS()), 10, 35, 20, WHITE);
        DrawText("SIMULATION COMPLETE", SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, 20, GREEN);
        
        EndDrawing();
    }
        
        free(planets_tab);
        CloseWindow();
        return 0;
    }