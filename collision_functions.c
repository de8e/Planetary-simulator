#include <math.h>
#include <stdlib.h>
#include "collision_functions.h"
#include "general_functions.h"
#include "motion_trajectory_functions.h"
#include "graphic_functions.h"
#include "utility_functions.h"
#include "raylib.h"


// Scans all planet pairs and checks whether their radii overlap. Records each colliding pair
// in collision_tab (up to max_pairs entries) and returns the total number of collisions found.
int detect_collisions(struct planet *planets_tab,
                      int num_planets,
                      struct collision_pair *collision_tab,
                      int max_pairs)
{

    // max_pairs is given by the operator or will be fixed by how many bodies the program can simulate


    if (!planets_tab || num_planets <= 0 || !collision_tab || max_pairs <= 0) {
        return 0;
    }

    int count = 0;

    for (int i = 0; i < num_planets; i++) {
        for (int j = i + 1; j < num_planets; j++) {
            float dx = planets_tab[j].position.x - planets_tab[i].position.x;
            float dy = planets_tab[j].position.y - planets_tab[i].position.y;

            float r2 = dx * dx + dy * dy;
            float r  = sqrtf(r2);

            float limit = planets_tab[i].radius + planets_tab[j].radius;

            if (r <= limit) {
                if (count < max_pairs) {
                    collision_tab[count].i = i;
                    collision_tab[count].j = j;
                    count++;
                } else {
                    //we stop when we reach the max_collisions number set, this number is set just to simplify the creation of this array and to not use malloc everytime?ss
                    return count;
                }
            }
        }
    }

    return count;
}


// Merges two colliding planets into one using conservation of momentum. The resulting body has
// a combined mass, a center-of-mass position and velocity, a volume-conserving radius, and
// the type of whichever planet was more massive.
struct planet merge_two(struct planet a, struct planet b)
{

    struct planet r = a; //we start from a, then we overwrite fields


    float m_tot = a.mass + b.mass;
    if (m_tot <= 0.0f) {
        r.mass = 0.0f;
        return r;
    }


    r.position.x = (a.mass * a.position.x + b.mass * b.position.x) / m_tot;
    r.position.y = (a.mass * a.position.y + b.mass * b.position.y) / m_tot;


    float px = a.mass * a.velocity.x + b.mass * b.velocity.x;
    float py = a.mass * a.velocity.y + b.mass * b.velocity.y;

    r.velocity.x = px / m_tot;
    r.velocity.y = py / m_tot;

    r.mass = m_tot;

    float r1 = a.radius;
    float r2 = b.radius;

    float vol1 = r1 * r1 * r1;
    float vol2 = r2 * r2 * r2;
    float vol_tot = vol1 + vol2;
    if (vol_tot > 0.0f) {
        r.radius = cbrtf(vol_tot); 
    }

    r.acceleration.x = 0.0f;
    r.acceleration.y = 0.0f;

    //We keep the massive body's type
    if (b.mass > a.mass) {
        for (int k = 0; k < 20; k++) {
            r.type[k] = b.type[k];
        }
    }
    return r;
}


#define MAX_COLLISIONS 100

// Detects and resolves all collisions in the planet array. Each colliding pair is merged into
// one body at index i; the other body is removed by swapping it with the last planet and
// decrementing the count. Returns EXIT_SUCCESS on success, EXIT_FAILURE on bad input.
int handle_collisions(struct planet *planets_tab,
                      int *num_planets)
{

    if (!planets_tab || !num_planets || *num_planets <= 0) {
        return EXIT_FAILURE;
    }

    struct collision_pair pairs[MAX_COLLISIONS];
    int n = detect_collisions(planets_tab, *num_planets, pairs, MAX_COLLISIONS);

    if (n <= 0) {
        return EXIT_SUCCESS; //There is no collision
    }

    // simple strategy: process each collision pair; remove body j, replace i
    for (int k = 0; k < n; k++) {
        int i = pairs[k].i;
        int j = pairs[k].j;

        if (i >= *num_planets || j >= *num_planets || i == j) {
            continue; //In these cases, invalid indexes or same body collision, the pair is useless
        }

        struct planet merged = merge_two(planets_tab[i], planets_tab[j]);

        //place the new planet at index i
        planets_tab[i] = merged;

        //Remove planet j by swapping with the last one then decrease the count
        int last = *num_planets - 1;
        if (j != last) {
            planets_tab[j] = planets_tab[last];
        }
        (*num_planets)--;
    }

    return EXIT_SUCCESS;
}