#include "raylib.h"
#include <math.h>
#include <string.h>
#include "general_functions.h"
#include "utility_functions.h"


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

    DrawCircleV((Vector2){planet.position[0]+SCREEN_WIDTH/2, planet.position[1]+SCREEN_HEIGHT/2}, planet.radius/6e5, color);
    DrawCircleLines(planet.position[0]+SCREEN_WIDTH/2, planet.position[1]+SCREEN_HEIGHT/2, planet.radius/6e5, BLACK);
    DrawText(planet.name, planet.position[0] - MeasureText(planet.name, 12)/2, planet.position[1] - planet.radius - 10, 12, WHITE);
}

//Draws all planets in the planets_tab array by calling draw_planet for each of them.
void draw_all_planets(struct planet *planets_tab, int num_planets, int SCREEN_WIDTH, int SCREEN_HEIGHT){
    if (planets_tab == NULL || num_planets <= 0) {
        return;
    }
    for (int i = 0; i < num_planets; i++) {
        draw_planet(planets_tab[i], SCREEN_WIDTH, SCREEN_HEIGHT);
    }
}

