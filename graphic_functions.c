#include "raylib.h"
#include <math.h>
#include <string.h>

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

    DrawCircleV((Vector2){planet.position[0], planet.position[1]}, planet.radius, color);
    DrawCircleLines(planet.position[0], planet.position[1], planet.radius, BLACK);
    DrawText(planet.name, planet.position[0] - MeasureText(planet.name, 12)/2, planet.position[1] - planet.radius - 10, 12, WHITE);
}

