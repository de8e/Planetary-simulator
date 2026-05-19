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


#define MENU_TYPE_COUNT 4
char *BODY_TYPES[MENU_TYPE_COUNT] = {
    "Star", "Rock Planet", "Gas Giant", "Asteroid"
};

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
        planets_tab[i].is_hovered = false;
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
    
    int SCREEN_WIDTH = GetScreenWidth();
    int SCREEN_HEIGHT = GetScreenHeight();
    Camera2D camera = { 0 };
    camera.zoom = 1.0f;  
    camera.target = World_center(planets_tab, num_planets);
    printf("Initial world center: (%.2f, %.2f)\n", camera.target.x, camera.target.y);
    camera.offset = (Vector2){ SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 }; 
    camera.rotation = 0.0f;

    struct Button play = { {10, 110, 60, 30}, ">>", false };
    struct Button pause = { {10, 110, 60, 30}, "| |", false };
    struct Button speed_1x = { {70, 110, 60, 30}, "1x", false };
    struct Button speed_2x = { {130, 110, 60, 30}, "2x", false };
    struct Button speed_4x = { {190, 110, 60, 30}, "4x", false };
    struct Button speed_10x = { {250, 110, 60, 30}, "10x", false };

    struct Menu menu = {
        .panel           = { 410, 10, 180, 280 },
        .name_input      = "",
        .type_index      = 0,
        .input_is_mass   = true,
        .value_input     = "",
        .add_body        = { {420, 240, 160, 30}, "Add Body", false },
        .delete_selected = { {420, 240, 160, 30}, "Delete",   false },
        .stop_sim        = { {420, 280, 160, 30}, "Stop",     false },
    };
    
    Vector2 mousePrevPos = { 0 };
    bool mouse_pressed = false;
    
    InitWindow(600,800, "Planetary Simulator");
    
    SetTargetFPS(60);

    int frame_count = 0;
    float t = 0.0f;
    int sim_speed = 1;
    int last_speed = 1;
    int followed_planet_index = -1; 

    while (!WindowShouldClose() && t <= TOTAL_TIME && num_planets > 0) {
        
        SCREEN_WIDTH = GetScreenWidth();
        SCREEN_HEIGHT = GetScreenHeight();
        Vector2 mouseCurrentPos = GetMousePosition();
        mouse_pressed = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
        float wheel = GetMouseWheelMove();

        sim_speed_control(&sim_speed, &last_speed, mouseCurrentPos, mouse_pressed, play, pause, speed_1x, speed_2x, speed_4x, speed_10x);
        simulate_frame(planets_tab, &num_planets, sim_speed, &frame_count, SCREEN_WIDTH, SCREEN_HEIGHT, &t);
        //print_planets(planets_tab, &num_planets, frame_count, SCREEN_WIDTH, SCREEN_HEIGHT);

        zoom_control(&camera, mouseCurrentPos, wheel);
        pan(planets_tab, num_planets, &camera, mouseCurrentPos, &mousePrevPos, IsMouseButtonDown(MOUSE_LEFT_BUTTON));
        follow_planet_with_camera(&camera, planets_tab, num_planets, mouse_pressed, SCREEN_WIDTH, SCREEN_HEIGHT, &followed_planet_index);

        BeginDrawing();

        ClearBackground(BLACK);
        BeginMode2D(camera);
        draw_all_planets(planets_tab, num_planets, SCREEN_WIDTH, SCREEN_HEIGHT);
        EndMode2D();
        draw_text_during_simulation(t, sim_speed, play, pause, speed_1x, speed_2x, speed_4x, speed_10x);
        draw_menu_panel(menu, SCREEN_WIDTH);

        EndDrawing();
    }

    while (!WindowShouldClose()) {

        SCREEN_WIDTH = GetScreenWidth();
        SCREEN_HEIGHT = GetScreenHeight();

        Vector2 mouseCurrentPos = GetMousePosition();
        float wheel = GetMouseWheelMove();

        zoom_control(&camera, mouseCurrentPos, wheel);
        pan(planets_tab, num_planets, &camera, mouseCurrentPos, &mousePrevPos, IsMouseButtonDown(MOUSE_LEFT_BUTTON));
        follow_planet_with_camera(&camera, planets_tab, num_planets, mouse_pressed, SCREEN_WIDTH, SCREEN_HEIGHT, &followed_planet_index);

        BeginDrawing();

        ClearBackground(BLACK);
        BeginMode2D(camera);
        draw_all_planets(planets_tab, num_planets, SCREEN_WIDTH, SCREEN_HEIGHT );
        EndMode2D();
        DrawText(TextFormat("Time: %.2f years", t / (365.25f * 86400.0f)), 10, 10, 20, WHITE);
        DrawText(TextFormat("FPS: %d", GetFPS()), 10, 35, 20, WHITE);
        simulation_complete_text(SCREEN_WIDTH, SCREEN_HEIGHT);
        
        EndDrawing();
    }
        free(planets_tab);
        CloseWindow();
        return 0;
}