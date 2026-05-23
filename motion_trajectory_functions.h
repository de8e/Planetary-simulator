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

/**
 * Updates the velocity of each planet based on its current acceleration and the time step.
 *
 * @param *planets_tab The table of planet structures
 * @param num_planets The number of planets in the array
 * @param dt The time step in seconds
 * Formula used (Euler integration):
 * velocity += acceleration * dt
 *
 * @return EXIT_SUCCESS if the update is successful, EXIT_FAILURE otherwise.
 */
int velocity(struct planet *planets_tab, int num_planets, float dt);

/**
 * Updates the position of each planet based on its current velocity and the time step.
 *
 * @param *planets_tab The table of planet structures
 * @param num_planets The number of planets in the array
 * @param dt The time step in seconds
 * Formula used (Euler integration):
 * position += velocity * dt
 *
 * @return EXIT_SUCCESS if the update is successful, EXIT_FAILURE otherwise.
 */
int position(struct planet *planets_tab, int num_planets, float dt);

/**
 * Initializes the previous_position field for Verlet integration by performing a first step with Euler integration.
 *
 * @param *planets_tab The table of planet structures
 * @param num_planets The number of planets in the array
 * @param dt The time step in seconds
 */
void init_verlet(struct planet *planets_tab, int num_planets, float dt);

/**
 * Performs a Verlet integration step to update the positions of the planets.
 *
 * @param *planets_tab The table of planet structures
 * @param num_planets The number of planets in the array
 * @param dt The time step in seconds
 * Formula used:
 * position(t+dt) = 2*position(t) - position(t-dt) + acceleration(t)*dt^2
 *
 * @return EXIT_SUCCESS if the update is successful, EXIT_FAILURE otherwise.
 */
int verlet_step(struct planet *planets_tab, int num_planets, float dt);

#endif