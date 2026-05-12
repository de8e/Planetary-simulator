#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "general_functions.h"

int main() {
    struct planet planet[3] = {
        {"Sun", "star", 1e30, 700000000, {0,0},{0,0}, {0,0} },
        {"Earth", "planet", 5e24, 6000000, {1.5,0},{0,3}, {0,0} },
        {"Mars", "planet", 6e23, 3000000, {2.3,0},{0,2}, {0,0} }
        }; 
    float **distances = distance_planets(planet, 3);
    printf("Distances between planets:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (i < j) {   
                printf("Distance between %s and %s: %.2e meters\n", planet[i].name, planet[j].name, distances[i][j]);
            }
        }
    }
    
    for (int i = 0; i < 3; i++) {
        free(distances[i]);
    }
    free(distances);
    return 0;
}
