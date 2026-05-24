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
        .vel_x_input        = "",
        .vel_y_input        = "",
        .list_scroll        = 0,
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

        if (mouseCurrentPos.x < SCREEN_WIDTH - 190)
            zoom_control(&camera, mouseCurrentPos, wheel);
        update_menu_list_scroll(&menu, mouseCurrentPos, wheel, SCREEN_WIDTH, num_planets);
        pan(planets_tab, num_planets, &camera, mouseCurrentPos, &mousePrevPos, IsMouseButtonDown(MOUSE_LEFT_BUTTON));
        follow_planet_with_camera(&camera, planets_tab, num_planets, mouse_pressed, SCREEN_WIDTH, SCREEN_HEIGHT, &followed_planet_index);

        BeginDrawing();

        ClearBackground(BLACK);
        BeginMode2D(camera);
        draw_all_planets(planets_tab, num_planets, camera, SCREEN_WIDTH, SCREEN_HEIGHT);
        EndMode2D();
        draw_text_during_simulation(t, sim_speed, play, pause, speed_1x, speed_2x, speed_4x, speed_10x);
        draw_menu_panel(menu, SCREEN_WIDTH, body_types, num_types, planets_tab, num_planets, followed_planet_index);
        menu_add_body(&menu, &planets_tab, &num_planets, mouseCurrentPos, mouse_pressed, SCREEN_WIDTH, body_types, planet_file);
        menu_delete_selected(&menu, &planets_tab, &num_planets, mouseCurrentPos, mouse_pressed, SCREEN_WIDTH, &followed_planet_index);

        EndDrawing();
    }

    while (!WindowShouldClose()) {
        SetTargetFPS(60);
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
        draw_all_planets(planets_tab, num_planets, camera, SCREEN_WIDTH, SCREEN_HEIGHT);
        EndMode2D();
        
        simulation_complete_text(SCREEN_WIDTH, SCREEN_HEIGHT, t);
        
        EndDrawing();
    }
        for (int i = 0; i < num_types; i++) free(body_types[i]);
        free(body_types);
        free(planets_tab);
        CloseWindow();
        return 0;
}