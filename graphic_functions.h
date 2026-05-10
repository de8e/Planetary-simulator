#ifndef GRAPHIC_FUNCTIONS_H
#define GRAPHIC_FUNCTIONS_H
#include "general_functions.h"

/**
 * Draws a planet.
 * 
 * @param planet The planet structure containing type, position and radius fields
 * 
 * The planet is drawn as a circle with a color based on its type and a radius proportional to its actual radius.
 * The radius is scaled down by a factor of 6e5 for better visualization. So that Earth appears with a radius of about 10 pixels. 
 * The planet's name is also displayed above it.
 * The following color scheme is used:   
    - Star:       Yellow
    - Rock Planet: Blue
    - Gas Giant:   Purple
    - Asteroid:    Gray
    - Unknown:     White
 * 
 */
void draw_planet(struct planet planet, int screen_width, int screen_height);

/**
 * Draws all planets in the planets_tab array by calling draw_planet for each of them.
 * Also draws each planet's trajectory trail.
 *
 * @param planets_tab An array of planet structures to draw
 * @param num_planets The number of planets in the array
 */
void draw_all_planets(struct planet *planets_tab, int num_planets, int screen_width, int screen_height);

/**
 * Appends the current position of each planet to its trail array.
 * When the trail is full (TRAIL_LENGTH points), the oldest point is dropped.
 *
 * @param planets_tab An array of planet structures to update
 * @param num_planets The number of planets in the array
 */
void update_trail(struct planet *planets_tab, int num_planets);
#endif