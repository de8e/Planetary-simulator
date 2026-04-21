#ifndef COLLISION_FUNCTIONS_H
#define COLLISION_FUNCTIONS_H
#include "general_functions.h"

typedef struct {
    int i;
    int j;
} collision_pair;

int detect_collisions(const planet *planets_tab,
                      int num_planets,
                      collision_pair *collision_tab,
                      int max_pairs);

planet merge_two(planet a, planet b);

int handle_collisions(planet *planets_tab,
                      int *num_planets);

#endif