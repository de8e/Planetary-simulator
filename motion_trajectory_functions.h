#ifndef MOTION_TRAJECTORY_FUNCTIONS_H
#define MOTION_TRAJECTORY_FUNCTIONS_H
#include "general_functions.h"

/*The following function calculates the acceleration of each planet based on gravitational forces*/
int acceleration(planet *planets_tab, int num_planets);

/*The following function updates the velocity of each planet based on its acceleration*/
int velocity(planet *planets_tab, int num_planets, float dt);

/*The following function updates the position of each planet based on its velocity*/
int position(planet *planets_tab, int num_planets, float dt);

#endif