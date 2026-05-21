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
 * @param SCREEN_WIDTH The width of the screen for coordinate transformation
 * @param SCREEN_HEIGHT The height of the screen for coordinate transformation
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
void draw_planet(struct planet planet, int SCREEN_WIDTH, int SCREEN_HEIGHT);

/**
 * Draws all trajectory trails then all planets on top, so planets always
 * appear above their own trail lines.
 * Calls draw_trail then draw_planet for each entry in planets_tab.
 *
 * @param *planets_tab The table of planet structures to draw
 * @param num_planets The number of planets in the array
 * @param SCREEN_WIDTH The width of the screen for coordinate transformation
 * @param SCREEN_HEIGHT The height of the screen for coordinate transformation
 * @param zoom The zoom level for scaling the trail thickness
 */
void draw_all_planets(struct planet *planets_tab, int num_planets, int SCREEN_WIDTH, int SCREEN_HEIGHT, int zoom);

/**
 * Draws the trajectory trail of a planet as a series of line segments.
 * Each segment connects two consecutive points in the planet's trail array.
 *
 * @param planet The planet structure containing the trail array and count
 * @param SCREEN_WIDTH The width of the screen for coordinate transformation
 * @param SCREEN_HEIGHT The height of the screen for coordinate transformation
 * @param zoom The zoom level for scaling the trail thickness
 *
 */
void draw_trail(struct planet planet, int SCREEN_WIDTH, int SCREEN_HEIGHT, int zoom);


/**
 * Calculates the center of the world by averaging the positions of all planets.
 *
 * @param *planets_tab The table of planet structures
 * @param num_planets The number of planets in the array
 *
 * Formula used:
 * center_x = (sum of all planet x positions) / num_planets
 * center_y = (sum of all planet y positions) / num_planets
 *
 * @return A Vector2 containing the world center coordinates in meters.
 */
Vector2 World_center(struct planet *planets_tab, int num_planets);

/**
 * Draws a "SIMULATION COMPLETE" message at the center of the screen with a simple animation effect.
 *
 * @param SCREEN_WIDTH The width of the screen for positioning the text
 * @param SCREEN_HEIGHT The height of the screen for positioning the text
 
 * The text will appear to scroll upwards from the center of the screen until it reaches its final position.
 */
void simulation_complete_text(int SCREEN_WIDTH, int SCREEN_HEIGHT);

#endif