#include "raylib.h"
#include <math.h>
#include <string.h>
#include "general_functions.h"
#include "utility_functions.h"


// planet radii are scaled separately so the Sun (7e8 m) appears as ~70 pixels
#define RADIUS_SCALE 1e7f
#define MIN_DRAW_RADIUS 5

//Draws a planet in a circular shape according to its position, radius and type
void draw_planet(struct planet planet, int SCREEN_WIDTH, int SCREEN_HEIGHT, float position_scale){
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

    int x = (int)(planet.position[0] / position_scale) + SCREEN_WIDTH / 2;
    int y = (int)(planet.position[1] / position_scale) + SCREEN_HEIGHT / 2;
    int draw_radius = (int)(planet.radius / RADIUS_SCALE);
    if (draw_radius < MIN_DRAW_RADIUS) draw_radius = MIN_DRAW_RADIUS;

    DrawCircleV((Vector2){x, y}, draw_radius, color);
    DrawCircleLines(x, y, draw_radius, BLACK);
    DrawText(planet.name, x - MeasureText(planet.name, 12) / 2, y - draw_radius - 10, 12, WHITE);
}

//Draws all planets in the planets_tab array by calling draw_planet for each of them.
void draw_all_planets(struct planet *planets_tab, int num_planets, int SCREEN_WIDTH, int SCREEN_HEIGHT){
    if (planets_tab == NULL || num_planets <= 0) {
        return;
    }

    // find the furthest planet from the center in any direction
    float max_pos = 1.0f;
    for (int i = 0; i < num_planets; i++) {
        if (fabsf(planets_tab[i].position[0]) > max_pos)
            max_pos = fabsf(planets_tab[i].position[0]);
        if (fabsf(planets_tab[i].position[1]) > max_pos)
            max_pos = fabsf(planets_tab[i].position[1]);
    }

    // scale so the furthest planet fits within 85% of the shorter half-screen dimension
    float half_screen = (float)(SCREEN_WIDTH < SCREEN_HEIGHT ? SCREEN_WIDTH : SCREEN_HEIGHT) / 2;
    float position_scale = max_pos / (half_screen * 0.85f);

    for (int i = 0; i < num_planets; i++) {
        draw_planet(planets_tab[i], SCREEN_WIDTH, SCREEN_HEIGHT, position_scale);
    }
}

