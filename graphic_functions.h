#ifndef GRAPHIC_FUNCTIONS_H
#define GRAPHIC_FUNCTIONS_H
#include "general_functions.h"

/**
 * Draws a planet.
 * 
 * @param planet The planet structure containing type, position and radius fields
 * 
 * The planet is drawn as a circle with a color based on its type and a radius proportional to its actual radius. 
    The planet's name is also displayed above it.
 * 
 */
void draw_planet(struct planet planet);

/**
 * Draws all planets in the planets_tab array by calling draw_planet for each of them.
 * 
 * @param planets_tab An array of planet structures to draw
 * @param num_planets The number of planets in the array
 */
void draw_all_planets(struct planet *planets_tab, int num_planets);
#endif