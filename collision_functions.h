#ifndef COLLISION_FUNCTIONS_H
#define COLLISION_FUNCTIONS_H
#include "general_functions.h"


typedef struct {
    int i;
    int j;
} collision_pair;

/*The following function detects collisions between planets and stores the indices of colliding pairs in the collision_tab array*/
int detect_collisions(struct  planet *planets_tab,
                      int num_planets,
                      collision_pair *collision_tab,
                      int max_pairs);

struct planet merge_two(struct planet a, struct planet b);

/*The following function handles collisions by merging colliding planets and updating the planet array*/
int handle_collisions(struct planet *planets_tab,
                      int *num_planets);

#endif
