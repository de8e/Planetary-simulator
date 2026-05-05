#ifndef MOTION_TRAJECTORY_FUNCTIONS_H
#define MOTION_TRAJECTORY_FUNCTIONS_H
#include "general_functions.h"

/**
 * Calculates the acceleration of each planet due to gravitational forces from all other planets.
 *
 * @param *planet_tab The table of planet structures
 * @param num_planets The number of planets in the array
 * the formulas used : 
 * F = G * (m1 * m2) / r^2 
 * a = F / m1 = G * m2 / r^2
    * where G is the gravitational constant, m1 and m2 are the masses of the planets, and r is the distance between them.

 * @return EXIT_SUCCESS if the calculation is successful, EXIT_FAILURE otherwise.
 */
int acceleration(struct planet *planets_tab, int num_planets);

/*The following function updates the velocity of each planet based on its acceleration*/
int velocity(struct planet *planets_tab, int num_planets, float dt);

/*The following function updates the position of each planet based on its velocity*/
int position(struct planet *planets_tab, int num_planets, float dt);


#endif