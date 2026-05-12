#include "raylib.h"
#include <math.h>
#include <string.h>
#include "general_functions.h"
#include "utility_functions.h"


// 1 pixel = POSITION_SCALE meters, sized so Mars's full orbit fits the 720px screen height
#define POSITION_SCALE 8e8f
// visual radius is mapped with a log scale so small bodies stay visible next to large ones
#define MIN_DRAW_RADIUS 4
#define MAX_DRAW_RADIUS 30



//Draws the trajectory trail of a planet as a series of line segments.
static void draw_trail(struct planet planet, int SCREEN_WIDTH, int SCREEN_HEIGHT){
    for (int i = 0; i < planet.trail_count - 1; i++) {
        int x1 = (int)(planet.trail[i][0] / POSITION_SCALE) + SCREEN_WIDTH / 2;
        int y1 = (int)(planet.trail[i][1] / POSITION_SCALE) + SCREEN_HEIGHT / 2;
        int x2 = (int)(planet.trail[i + 1][0] / POSITION_SCALE) + SCREEN_WIDTH / 2;
        int y2 = (int)(planet.trail[i + 1][1] / POSITION_SCALE) + SCREEN_HEIGHT / 2;
        DrawLine(x1, y1, x2, y2, DARKGRAY);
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

    int x = (int)(planet.position[0] / POSITION_SCALE) + SCREEN_WIDTH / 2;
    int y = (int)(planet.position[1] / POSITION_SCALE) + SCREEN_HEIGHT / 2;
    int draw_radius = (int)(logf(planet.radius) * 2.5f - 17.0f);
    if (draw_radius < MIN_DRAW_RADIUS) draw_radius = MIN_DRAW_RADIUS;
    if (draw_radius > MAX_DRAW_RADIUS) draw_radius = MAX_DRAW_RADIUS;

    DrawCircleV((Vector2){x, y}, draw_radius, color);
    DrawCircleLines(x, y, draw_radius, BLACK);
    DrawText(planet.name, x - MeasureText(planet.name, 12) / 2, y - draw_radius - 10, 12, WHITE);
}

//Draws all planets in the planets_tab array by calling draw_planet for each of them.
void draw_all_planets(struct planet *planets_tab, int num_planets, int SCREEN_WIDTH, int SCREEN_HEIGHT){
    if (planets_tab == NULL || num_planets <= 0) {
        return;
    }
    for (int i = 0; i < num_planets; i++) {
        draw_trail(planets_tab[i], SCREEN_WIDTH, SCREEN_HEIGHT);
    }
    for (int i = 0; i < num_planets; i++) {
        draw_planet(planets_tab[i], SCREEN_WIDTH, SCREEN_HEIGHT);
    }
}

