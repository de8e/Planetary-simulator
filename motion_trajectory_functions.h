#ifndef MOTION_TRAJECTORY_FUNCTIONS_H
#define MOTION_TRAJECTORY_FUNCTIONS_H
#include "general_functions.h"

int acceleration(planet *planets_tab, int num_planets);
int velocity(planet *planets_tab, int num_planets, float dt);
int position(planet *planets_tab, int num_planets, float dt);

#endif