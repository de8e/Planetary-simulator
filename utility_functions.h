#ifndef UTILITY_FUNCTIONS_H
#define UTILITY_FUNCTIONS_H
#include "general_functions.h"

/**
 * Prints the details of each planet to the console.
 * Fields printed: name, type, mass, radius, position, velocity and acceleration.
 *
 * @param *planets_tab The table of planet structures
 * @param *num_planets The number of planets in the array
 * @param frame_count The current frame number for logging purposes
 * @param SCREEN_WIDTH The width of the screen for boundary checking
 * @param SCREEN_HEIGHT The height of the screen for boundary checking
 *
 * Output format (one line per planet):
 * Planet 0: Name='Sun', Type='Star', Mass=1.00e+30 kg, Radius=7.00e+08 m,
 *           Position=(0.00, 0.00), Velocity=(0.00, 0.00), Acceleration=(0.00, 0.00)
 */
void print_planets(struct planet *planets_tab, int *num_planets, int frame_count, int SCREEN_WIDTH, int SCREEN_HEIGHT);

#endif 