#ifndef GRAPHIC_FUNCTIONS_H
#define GRAPHIC_FUNCTIONS_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "raylib.h"
#include "general_functions.h"
#include "motion_trajectory_functions.h"
#include "utility_functions.h"



/**
 * Draws a single planet as a filled circle with its name label above it.
 *
 * @param planet The planet structure containing type, position and radius fields
 *
 * Scaling:
 * - Position: divided by POSITION_SCALE (8e8 m/pixel), then offset to screen center
 * - Radius:   divided by RADIUS_SCALE (1e7 m/pixel), minimum MIN_DRAW_RADIUS pixels
 * Color scheme based on planet type:
 *   - Star:        Yellow
 *   - Rock Planet: Blue
 *   - Gas Giant:   Purple
 *   - Asteroid:    Gray
 *   - Unknown:     White
 */
void draw_planet(struct planet planet);

/**
 * Draws all trajectory trails then all planets on top, so planets always
 * appear above their own trail lines.
 * Calls draw_trail then draw_planet for each entry in planets_tab.
 *
 * @param *planets_tab The table of planet structures to draw
 * @param num_planets The number of planets in the array
 */
void draw_all_planets(struct planet *planets_tab, int num_planets);




#endif