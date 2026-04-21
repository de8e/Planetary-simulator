#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "general_functions.h"

// Each planet is represented as a struct (type, mass, radius, position, velocity, acceleration)
struct planet {
    char type[20];
    float mass;
    float radius;
    float position[2];
    float velocity[2];
    float acceleration[2];
};


// All planets are stored in an array of structs (planet)
float** distance(struct planet *planets_tab, int num_planets) {
    // Euclidean distances between all planets in a 2D space.
    // Returns a 2D matrix where distances[i][j] is the distance between planet i and j.
    
    // Error checking: validate inputs
    if (planets_tab == NULL) {
        fprintf(stderr, "Error: planets_tab is NULL\n");
        return NULL;
    }
    if (num_planets <= 0) {
        fprintf(stderr, "Error: invalid number of planets (%d)\n", num_planets);
        return NULL;
    }
    
    // Allocate 2D array for distances
    float **distances = malloc(num_planets * sizeof(float *));
    if (distances == NULL) {
        fprintf(stderr, "Error: failed to allocate distance matrix\n");
        return NULL;
    }
    
    for (int i = 0; i < num_planets; i++) {
        distances[i] = malloc(num_planets * sizeof(float));
        if (distances[i] == NULL) {
            fprintf(stderr, "Error: failed to allocate row %d\n", i);
            // Free previously allocated memory
            for (int j = 0; j < i; j++) {
                free(distances[j]);
            }
            free(distances);
            return NULL;
        }
    }
    
    // Calculate distance between each pair of planets
    for (int i = 0; i < num_planets; i++) {
        for (int j = 0; j < num_planets; j++) {
            float dx = planets_tab[i].position[0] - planets_tab[j].position[0];
            float dy = planets_tab[i].position[1] - planets_tab[j].position[1];
            distances[i][j] = sqrt(dx * dx + dy * dy );
        }
    }
    
    return distances;
}

