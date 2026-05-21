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
int detect_collisions(struct planet *planets_tab, int num_planets, struct collision_pair *collision_tab,
                      int max_pairs){
    if (!planets_tab || num_planets <= 0 || !collision_tab || max_pairs <= 0) {
        return 0;
    }

    int count = 0;

    for (int i = 0; i < num_planets; i++) {
        for (int j = i + 1; j < num_planets; j++) {
            float dx = planets_tab[j].position.x - planets_tab[i].position.x;
            float dy = planets_tab[j].position.y - planets_tab[i].position.y;

            float r2 = dx * dx + dy * dy;

            float limit = planets_tab[i].radius + planets_tab[j].radius;

            if (r2 <= limit * limit) {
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
struct planet merge_two(struct planet a, struct planet b) {

    struct planet r = a; // a will always be th emost massive
    
    float m_tot = a.mass + b.mass;
    if (m_tot <= 0.0f) {
        r.mass = 0.0f;
        strcpy(r.name, "Remnant");
        return r;
    }
    
    // Centre de masse
    r.position.x = (a.mass * a.position.x + b.mass * b.position.x) / m_tot;
    r.position.y = (a.mass * a.position.y + b.mass * b.position.y) / m_tot;
    
    // Vitesse du centre de masse (conservation de la quantité de mouvement)
    r.velocity.x = (a.mass * a.velocity.x + b.mass * b.velocity.x) / m_tot;
    r.velocity.y = (a.mass * a.velocity.y + b.mass * b.velocity.y) / m_tot;
    
    r.mass = m_tot;
    
    // Conservation du volume (pas de la somme des rayons !)
    float vol_a = a.radius * a.radius * a.radius;
    float vol_b = b.radius * b.radius * b.radius;
    r.radius = cbrtf(vol_a + vol_b);
    
    r.acceleration.x = 0.0f;
    r.acceleration.y = 0.0f;
    
    int needed = snprintf(NULL, 0, "%s_%s", a.name, b.name);
    if (needed >= (int)sizeof(r.name)) {
        strncpy(r.name, a.name, 11);
        r.name[11] = '\0';
        strncat(r.name, "+", sizeof(r.name) - strlen(r.name) - 1);
        strncat(r.name, b.name, 6);
    } else {
        strncpy(r.name, a.name, sizeof(r.name) - 1);
        r.name[sizeof(r.name) - 1] = '\0';
        strncat(r.name, "_", sizeof(r.name) - strlen(r.name) - 1);
        strncat(r.name, b.name, sizeof(r.name) - strlen(r.name) - 1);
    }
     
    printf("Merged %s and %s into '%s'\n", 
    a.name, b.name, r.name);
    
    return r;
}

#define MAX_COLLISIONS 100

// Detects and resolves all collisions in the planet array. Each colliding pair is merged into
// one body at index i; the other body is removed by swapping it with the last planet and
// decrementing the count. Returns EXIT_SUCCESS on success, EXIT_FAILURE on bad input.
int handle_collisions(struct planet *planets_tab, int *num_planets) {
    if (!planets_tab || !num_planets || *num_planets <= 0) {
        return EXIT_FAILURE;
    }

    struct collision_pair pairs[MAX_COLLISIONS];
    int n = detect_collisions(planets_tab, *num_planets, pairs, MAX_COLLISIONS);

    if (n <= 0) {
        return EXIT_SUCCESS;
    }

    for (int k = n - 1; k >= 0; k--) {
        int i = pairs[k].i;
        int j = pairs[k].j;
        
        if (i >= *num_planets || j >= *num_planets || i == j) {
            continue;
        }
        
        if (i > j) {
            int tmp = i;
            i = j;
            j = tmp;
        }
        
        if (planets_tab[i].mass < planets_tab[j].mass) {
            struct planet merged = merge_two(planets_tab[j], planets_tab[i]);
            planets_tab[i] = merged;
            } 
        else {
            struct planet merged = merge_two(planets_tab[i], planets_tab[j]);  
            planets_tab[i] = merged;
            }
        int last = *num_planets - 1;
        if (j != last) {
            planets_tab[j] = planets_tab[last];
        }
        (*num_planets)--;
    }
    
    return EXIT_SUCCESS;
}