#ifndef UTILITY_FUNCTIONS_H
#define UTILITY_FUNCTIONS_H
#include "general_functions.h"

/**
 * Prints the details of each planet in the planets_tab array to the console, including name, type, mass, radius, position, velocity and acceleration.
 

 * @param *planet_tab The table of planet structures containing radius and type fields
 * @param num_planets The number of planets in the array
    * The output format is: 
    Planet 0: Name='Sun', Type='Star', Mass=1.00e+30 kg, Radius=7.00e+08 m, Position=(0.00, 0.00), Velocity=(0.00, 0.00), Acceleration=(0.00, 0.00)
 */
void print_planets(struct planet *planets_tab, int num_planets);

#endif 