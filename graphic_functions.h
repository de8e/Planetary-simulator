#ifndef GRAPHIC_FUNCTIONS_H
#define GRAPHIC_FUNCTIONS_H
#include "general_functions.h"

/**
 * Draws a single planet as a filled circle with its name label above it.
 *
 * @param planet The planet structure containing type, position and radius fields
 * @param screen_width The width of the window in pixels
 * @param screen_height The height of the window in pixels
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
void draw_planet(struct planet planet, int screen_width, int screen_height);

/**
 * Draws all trajectory trails then all planets on top, so planets always
 * appear above their own trail lines.
 * Calls draw_trail then draw_planet for each entry in planets_tab.
 *
 * @param *planets_tab The table of planet structures to draw
 * @param num_planets The number of planets in the array
 * @param screen_width The width of the window in pixels
 * @param screen_height The height of the window in pixels
 */
void draw_all_planets(struct planet *planets_tab, int num_planets, int screen_width, int screen_height);

/**
 * Appends the current position of each planet to its trail array.
 * While the trail has fewer than TRAIL_LENGTH points, positions are added at the end.
 * Once the trail is full, the entire array shifts left by one to drop the oldest
 * point and the new position is written at the last slot.
 *
 * @param *planets_tab The table of planet structures to update
 * @param num_planets The number of planets in the array
 */
void update_trail(struct planet *planets_tab, int num_planets);
#endif