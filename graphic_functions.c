#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "raylib.h"
#include "general_functions.h"
#include "motion_trajectory_functions.h"
#include "graphic_functions.h"

#include "rlgl.h"

//Draws the trajectory trail of a planet as a series of line segments.
void draw_trail(struct planet planet) {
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
    rlBegin(RL_LINES);
    rlColor4ub(color.r, color.g, color.b, 255);
    for (int i = 0; i < planet.trail_count - 1; i++) {
        int idx1 = (planet.trail_start + i) % TRAIL_LENGTH;
        int idx2 = (planet.trail_start + i + 1) % TRAIL_LENGTH;
        float x1 = planet.trail[idx1].x / POSITION_SCALE;
        float y1 = planet.trail[idx1].y / POSITION_SCALE;
        float x2 = planet.trail[idx2].x / POSITION_SCALE;
        float y2 = planet.trail[idx2].y / POSITION_SCALE;
        rlVertex2f(x1, y1);
        rlVertex2f(x2, y2);
    }
    rlEnd();
}

//Draws a planet in a circular shape according to its position, radius and type
void draw_planet(struct planet planet){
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

    int x = (int)(planet.position.x / POSITION_SCALE);
    int y = (int)(planet.position.y / POSITION_SCALE);
    int draw_radius = (int)(planet.radius / RADIUS_SCALE);
    if (draw_radius < MIN_DRAW_RADIUS) draw_radius = MIN_DRAW_RADIUS;

    DrawCircleV((Vector2){x, y}, draw_radius, color);
    DrawCircleLines(x, y, draw_radius, BLACK);
    DrawText(planet.name, x - MeasureText(planet.name, 12) / 2, y - draw_radius - 10, 12, WHITE);
}

// Draws all trajectory trails then all on screen planets on top
void draw_all_planets(struct planet *planets_tab, int num_planets, Camera2D camera, int SCREEN_WIDTH, int SCREEN_HEIGHT) {
    if (planets_tab == NULL || num_planets <= 0) return;
    
    float margin = 200.0f;  // marge en pixels
    
    for (int i = 0; i < num_planets; i++) {
        float pixel_x = planets_tab[i].position.x / POSITION_SCALE;
        float pixel_y = planets_tab[i].position.y / POSITION_SCALE;
        
        if (pixel_x > 2 * - SCREEN_WIDTH -margin && pixel_x < 2 * SCREEN_WIDTH / camera.zoom + margin &&
            pixel_y > 2 * - SCREEN_HEIGHT -margin && pixel_y < 2 * SCREEN_HEIGHT / camera.zoom + margin) {
            draw_trail(planets_tab[i]);
            draw_planet(planets_tab[i]);
        }
    }
}
//Draws a "SIMULATION COMPLETE" message at the center of the screen with a simple animation effect to the top.
void simulation_complete_text(int SCREEN_WIDTH, int SCREEN_HEIGHT, float t) {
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

    DrawText(TextFormat("Time: %.2f years", t / (365.25f * 86400.0f)), 10, 10, 20, WHITE);
    DrawText(TextFormat("FPS: %d", GetFPS()), 10, 35, 20, WHITE);
}