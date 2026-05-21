#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "raylib.h"
#include "general_functions.h"
#include "motion_trajectory_functions.h"
#include "graphic_functions.h"
#include "utility_functions.h"

//Draws the trajectory trail of a planet as a series of line segments.
void draw_trail(struct planet planet, int SCREEN_WIDTH, int SCREEN_HEIGHT, int zoom) {
    Color color;
    float thickness = 2.5 / zoom; 
    if (thickness <= 2.5f) thickness = 2.5f;
    if (thickness > 8.0f) thickness = 8.0f;
    if (strcmp(planet.type, "Star") == 0) {
        color = YELLOW;
    } else if (strcmp(planet.type, "Rock Planet") == 0) {
        color = BLUE;
    } else if (strcmp(planet.type, "Gas Giant") == 0) {
        color = PURPLE;
    } else if (strcmp(planet.type, "Asteroid") == 0) {
        color = GRAY;
    } else {
        color = WHITE;
    }
    for (int i = 0; i < planet.trail_count - 1; i++) {
        int idx1 = (planet.trail_start + i) % TRAIL_LENGTH;
        int idx2 = (planet.trail_start + i + 1) % TRAIL_LENGTH;
        int x1 = (int)(planet.trail[idx1].x / POSITION_SCALE) + SCREEN_WIDTH / 2;
        int y1 = (int)(planet.trail[idx1].y / POSITION_SCALE) + SCREEN_HEIGHT / 2;
        int x2 = (int)(planet.trail[idx2].x / POSITION_SCALE) + SCREEN_WIDTH / 2;
        int y2 = (int)(planet.trail[idx2].y / POSITION_SCALE) + SCREEN_HEIGHT / 2;
        DrawLineEx((Vector2){x1, y1}, (Vector2){x2, y2}, thickness, color);
    }   
}

//Draws a planet in a circular shape according to its position, radius and type
void draw_planet(struct planet planet, int SCREEN_WIDTH, int SCREEN_HEIGHT){
    Color color;
    if (strcmp(planet.type, "Star") == 0) {
        color = YELLOW;
    } else if (strcmp(planet.type, "Rock Planet") == 0) {
        color = BLUE;
    } else if (strcmp(planet.type, "Gas Giant") == 0) {
        color = PURPLE;
    } else if (strcmp(planet.type, "Asteroid") == 0) {
        color = GRAY;
    } else {
        color = WHITE;
    }

    int x = (int)(planet.position.x / POSITION_SCALE) + SCREEN_WIDTH / 2;
    int y = (int)(planet.position.y / POSITION_SCALE) + SCREEN_HEIGHT / 2;
    int draw_radius = (int)(planet.radius / RADIUS_SCALE);
    if (draw_radius < MIN_DRAW_RADIUS) draw_radius = MIN_DRAW_RADIUS;

    DrawCircleV((Vector2){x, y}, draw_radius, color);
    DrawCircleLines(x, y, draw_radius, BLACK);
    DrawText(planet.name, x - MeasureText(planet.name, 12) / 2, y - draw_radius - 10, 12, WHITE);
}

//Draws all planets in the planets_tab array by calling draw_planet for each of them.
void draw_all_planets(struct planet *planets_tab, int num_planets, int SCREEN_WIDTH, int SCREEN_HEIGHT, int zoom) {
    if (planets_tab == NULL || num_planets <= 0) {
        return;
    }
    for (int i = 0; i < num_planets; i++) {
        draw_trail(planets_tab[i], SCREEN_WIDTH, SCREEN_HEIGHT, zoom);
    }
    for (int i = 0; i < num_planets; i++) {
        draw_planet(planets_tab[i], SCREEN_WIDTH, SCREEN_HEIGHT);
    }
}

//Calculates the center of the world by averaging the positions of all planets, returns a Vector2
Vector2 World_center(struct planet *planets_tab, int num_planets) {
    Vector2 center = {0, 0};
    for (int i = 0; i < num_planets; i++) {
        center.x += planets_tab[i].position.x;
        center.y += planets_tab[i].position.y;
    }
    center.x /= POSITION_SCALE;
    center.y /= POSITION_SCALE;
    center.x /= num_planets;
    center.y /= num_planets;
    return center;
}

void simulation_complete_text(int SCREEN_WIDTH, int SCREEN_HEIGHT) {
    static float start_time = 0;
    static int animation_done = 0;
    float elapsed;
    int y_position;
    
    if (start_time == 0) {
        start_time = GetTime();
    }
    elapsed = GetTime() - start_time;
    if (!animation_done && elapsed < 1.0f) {
        float t = elapsed; 
        y_position = (int)(20 + (1 - t) * (SCREEN_HEIGHT / 2 - 20));
        DrawText("SIMULATION COMPLETE", SCREEN_WIDTH / 2 - 250, y_position, 40, GREEN);
    } else {
        animation_done = 1;
        DrawText("SIMULATION COMPLETE", SCREEN_WIDTH / 2 - 250, 20, 40, GREEN);
    }
}