#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "HUD.h"
#include "raylib.h"
#include "general_functions.h"
#include "motion_trajectory_functions.h"
#include "graphic_functions.h"

#include "loader_planet.h"
#include "collision_functions.h"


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

int main(int argc, char *argv[]){
    const char *planet_file;
    if (argc > 1) {
        planet_file = argv[1];
    } else {
        planet_file = "planets.txt";
    }
    int num_planets = 0;
    struct planet *planets_tab = load_planets_from_file(planet_file, &num_planets);
    if (planets_tab == NULL) {
        fprintf(stderr, "Failed to load planets from file\n");
        free(planets_tab);
        return 1;
    }

    int num_types = 0;
    char **body_types = load_types_from_file(planet_file, &num_types);
    if (body_types == NULL) {
        fprintf(stderr, "Failed to load types from file\n");
        free(planets_tab);
        free(body_types);
        return 1;
    }

    InitWindow(600, 800, "Planetary Simulator");

    int SCREEN_WIDTH = GetScreenWidth();
    int SCREEN_HEIGHT = GetScreenHeight();
    Camera2D camera = { 0 };
    camera.zoom = 1.0f;
    camera.target = World_center(planets_tab, num_planets);
    camera.offset = (Vector2){ SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f };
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
        .active_field       = 0,
        .computed_display   = "",
        .pos_x_input        = "",
        .pos_y_input        = "",
        .add_body        = { {420, 240, 160, 30}, "Add Body", false },
        .delete_selected = { {420, 240, 160, 30}, "Delete",   false },
        .stop_sim        = { {420, 280, 160, 30}, "Stop",     false },
    };

    Vector2 mousePrevPos = { 0 };
    bool mouse_pressed = false;

    int frame_count = 0;
    float t = 0.0f;
    int sim_speed = 10;
    int last_speed = sim_speed;
    int followed_planet_index = -1;  
    Vector2 mouseCurrentPos = GetMousePosition();
    init_verlet(planets_tab, num_planets, TIME_STEP);

    while (!WindowShouldClose() && t < 3.15e8f && !menu_stop_sim(&menu, mouseCurrentPos, mouse_pressed, SCREEN_WIDTH, num_planets)) {
        
        SetTargetFPS(140);

        if (menu_stop_sim(&menu, mouseCurrentPos, mouse_pressed, SCREEN_WIDTH, num_planets)) break;

        SCREEN_WIDTH = GetScreenWidth();
        SCREEN_HEIGHT = GetScreenHeight();
        camera.offset = (Vector2){ SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f };
        Vector2 mouseCurrentPos = GetMousePosition();
        mouse_pressed = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
        float wheel = GetMouseWheelMove();

        sim_speed_control(&sim_speed, &last_speed, mouseCurrentPos, mouse_pressed, play, pause, speed_1x, speed_2x, speed_4x, speed_10x);
        update_menu_focus(&menu, mouseCurrentPos, mouse_pressed, SCREEN_WIDTH, num_planets);
        update_menu_typing(&menu);
        update_menu_type(&menu, mouseCurrentPos, mouse_pressed, SCREEN_WIDTH, num_types, num_planets);
        update_menu_compute(&menu, mouseCurrentPos, mouse_pressed, SCREEN_WIDTH, body_types, num_planets);

        if(sim_speed > 0) {
            simulate_frame(planets_tab, &num_planets, sim_speed, &frame_count, SCREEN_WIDTH, SCREEN_HEIGHT, &t);
            handle_collisions(planets_tab, &num_planets);
        }
        else {
            SetTargetFPS(10);
        }
        //print_planets(planets_tab, &num_planets, frame_count, SCREEN_WIDTH, SCREEN_HEIGHT);

        zoom_control(&camera, mouseCurrentPos, wheel);
        pan(planets_tab, num_planets, &camera, mouseCurrentPos, &mousePrevPos, IsMouseButtonDown(MOUSE_LEFT_BUTTON));
        follow_planet_with_camera(&camera, planets_tab, num_planets, mouse_pressed, SCREEN_WIDTH, SCREEN_HEIGHT, &followed_planet_index);

        BeginDrawing();

        ClearBackground(BLACK);
        BeginMode2D(camera);
        draw_all_planets(planets_tab, num_planets, camera.zoom);
        EndMode2D();
        draw_text_during_simulation(t, sim_speed, play, pause, speed_1x, speed_2x, speed_4x, speed_10x);
        draw_menu_panel(menu, SCREEN_WIDTH, body_types, num_types, planets_tab, num_planets);
        menu_add_body(&menu, &planets_tab, &num_planets, mouseCurrentPos, mouse_pressed, SCREEN_WIDTH, body_types, planet_file);
        menu_delete_selected(&menu, &planets_tab, &num_planets, mouseCurrentPos, mouse_pressed, SCREEN_WIDTH, &followed_planet_index);

        EndDrawing();
    }

    while (!WindowShouldClose()) {

        SCREEN_WIDTH = GetScreenWidth();
        SCREEN_HEIGHT = GetScreenHeight();
        camera.offset = (Vector2){ SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f };

        Vector2 mouseCurrentPos = GetMousePosition();
        float wheel = GetMouseWheelMove();

        zoom_control(&camera, mouseCurrentPos, wheel);
        pan(planets_tab, num_planets, &camera, mouseCurrentPos, &mousePrevPos, IsMouseButtonDown(MOUSE_LEFT_BUTTON));

        BeginDrawing();

        ClearBackground(BLACK);
        BeginMode2D(camera);
        draw_all_planets(planets_tab, num_planets, camera.zoom);
        EndMode2D();
        DrawText(TextFormat("Time: %.2f years", t / (365.25f * 86400.0f)), 10, 10, 20, WHITE);
        DrawText(TextFormat("FPS: %d", GetFPS()), 10, 35, 20, WHITE);
        simulation_complete_text(SCREEN_WIDTH, SCREEN_HEIGHT);
        
        EndDrawing();
    }
        for (int i = 0; i < num_types; i++) free(body_types[i]);
        free(body_types);
        free(planets_tab);
        CloseWindow();
        return 0;
}