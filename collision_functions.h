#ifndef COLLISION_FUNCTIONS_H
#define COLLISION_FUNCTIONS_H
#include "general_functions.h"
#include "raylib.h"

/* Stores the indices of two planets that are colliding. */
struct collision_pair{
    int i;
    int j;
};

/**
 * Detects collisions between all pairs of planets.
 * A collision is detected when the distance between two planets is less than
 * or equal to the sum of their radii.
 *
 * @param *planets_tab The table of planet structures
 * @param num_planets The number of planets in the array
 * @param *collision_tab The array where colliding pairs (i, j) are stored
 * @param max_pairs The maximum number of collision pairs to record
 *
 * @return The number of collisions detected.
 */
int detect_collisions(struct planet *planets_tab,
                      int num_planets,
                      struct collision_pair *collision_tab,
                      int max_pairs);

/**
 * Merges two planets into one, conserving mass, momentum and volume.
 * Formulas used:
 * position_merged = (m_a * pos_a + m_b * pos_b) / (m_a + m_b)  (center of mass)
 * velocity_merged = (m_a * vel_a + m_b * vel_b) / (m_a + m_b)  (conservation of momentum)
 * radius_merged   = cbrt(radius_a^3 + radius_b^3)               (conservation of volume)
 * The resulting type is taken from the more massive of the two planets.
 *
 * @param a The first planet
 * @param b The second planet
 *
 * @return A new planet struct representing the merged body.
 */
struct planet merge_two(struct planet a, struct planet b);

/**
 * Handles all current collisions in one pass by calling detect_collisions
 * then merging each colliding pair with merge_two.
 * The merged planet replaces the first body (index i) and the second body
 * (index j) is removed by swapping it with the last planet in the array.
 *
 * @param *planets_tab The table of planet structures
 * @param *num_planets Pointer to the number of planets (decremented on each merge)
 *
 * @return EXIT_SUCCESS if the pass completes, EXIT_FAILURE on invalid input.
 */
int handle_collisions(struct planet *planets_tab,
                      int *num_planets);

#endif
