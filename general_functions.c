#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include "HUD.h"
#include "raylib.h"
#include "general_functions.h"
#include "motion_trajectory_functions.h"
#include "graphic_functions.h"



// Euclidean distances between all planets in a 2D space.
// Returns a 2D matrix where distances[i][j] is the distance between planet i and j.

float** distance_planets(struct planet *planets_tab, int num_planets) {
    
    if (planets_tab == NULL) {
        fprintf(stderr, "Error: planets_tab is NULL\n");
        return NULL;
    }
    if (num_planets <= 0) {
        fprintf(stderr, "Error: invalid number of planets (%d)\n", num_planets);
        return NULL;
    }
    float **distances = malloc(num_planets * sizeof(float *));
    if (distances == NULL) {
        fprintf(stderr, "Error: failed to allocate distance matrix\n");
        return NULL;
    }
    for (int i = 0; i < num_planets; i++) {
        distances[i] = malloc(num_planets * sizeof(float));
        if (distances[i] == NULL) {
            fprintf(stderr, "Error: failed to allocate row %d\n", i);
            for (int j = 0; j < i; j++) {
                free(distances[j]);
            }
            free(distances);
            return NULL;
        }
    }
    for (int i = 0; i < num_planets; i++) {
        for (int j = 0; j < i; j++) {
            float dx = planets_tab[i].position.x - planets_tab[j].position.x;
            float dy = planets_tab[i].position.y - planets_tab[j].position.y;
            distances[i][j] = sqrt(dx * dx + dy * dy );
        }
    }
    return distances; 
}

//Checks the type of a planet and gives the average density based on its type. Returns 0 if the type is unknown.
float density_planet(struct planet planet) {
    float density = 0; // kg/m^3
    if (strcmp(planet.type, "Star") == 0) {
        density = 1.41e3; 
    } else if (strcmp(planet.type, "Rock Planet") == 0) {
        density = 3.9e3; 
    }
    else if (strcmp(planet.type, "Gas Giant") == 0) {
        density = 1.33e3; 
    }
    else if (strcmp(planet.type, "Asteroid") == 0) {
        density = 2e3; 
    }
    return density;
}


//Based on the mass and type of a planet, calculates its radius using the formula: density = mass / volume.
float radius_planet(struct planet planet) {
    float radius = 0; // m
    float mass = planet.mass; // kg
    float density = density_planet(planet); // kg/m^3
    if (density == 0) {
        return 0;
    }  
    else {
        radius = cbrtf((3 * mass) / (4 * 3.14159 * density)); 
    }
    return radius;
}

//Based on the radius and type of a planet, calculates its mass using the formula: density = mass / volume.
float mass_planet(struct planet planet) {
    float mass = 0; // kg
    float radius = planet.radius; // m
    float density = density_planet(planet); // kg/m^3
    if (density == 0) {
        return 0;
    }  
    else {
        mass = density * (4.0/3.0) * 3.14159 * powf(radius, 3); 
    }
    return mass;
}

//Completes the planet structure by calculating missing radius or mass values based on the type and known values. Also checks for unknown types and prints a warning.
//also deletes planets that go out of bounds and prints a message when this happens with the frame when it happened. The bounds are set to 5 times the screen height in either direction.
void update_planets(struct planet **planets_tab, int *num_planets, int frame_count) {
    int i = 0;
    int deleted_count = 0;
    while (i < *num_planets) {
        // Check for unknown type
        if (density_planet((*planets_tab)[i]) == 0) {
            printf("Warning: planet '%s' has unknown type '%s', cannot calculate density\n", 
                   (*planets_tab)[i].name, (*planets_tab)[i].type);
        }
        
        // Calculate missing radius or mass 
        if ((*planets_tab)[i].radius == 0) {
            (*planets_tab)[i].radius = radius_planet((*planets_tab)[i]); 
        }
        
        if ((*planets_tab)[i].mass == 0) {
            (*planets_tab)[i].mass = mass_planet((*planets_tab)[i]); 
        }

        // Check bounds
        if ((*planets_tab)[i].position.x > 5 * 1400 * POSITION_SCALE || 
            (*planets_tab)[i].position.x < -5 * 1400 * POSITION_SCALE ||
            (*planets_tab)[i].position.y > 5 * 1400 * POSITION_SCALE || 
            (*planets_tab)[i].position.y < -5 * 1400 * POSITION_SCALE) {
            deleted_count++;
            printf("Deleting planet '%s' (out of bounds at frame %d)\n", 
                   (*planets_tab)[i].name, frame_count);
            
            (*planets_tab)[i] = (*planets_tab)[(*num_planets) - 1];
            (*num_planets)--;
    
            if (*num_planets > 0) {
                struct planet *temp = realloc(*planets_tab, (*num_planets) * sizeof(struct planet));
                if (temp == NULL) {
                    printf("Error: realloc failed at frame %d\n", frame_count);
                } else {
                    *planets_tab = temp;
                }
            } else {
                free(*planets_tab);
                *planets_tab = NULL;
            }
        } else {
            i++;  
        }
    }
    if (deleted_count > 0) {
        printf("Deleted %d planet(s) at frame %d, there are still %d remaining\n", 
               deleted_count, frame_count, *num_planets);
    }
}



//Adds the current position of each planet to its trail. Shifts the array when full so the oldest point is dropped.
void update_trail(struct planet *planets_tab, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        int idx = (planets_tab[i].trail_start + planets_tab[i].trail_count) % TRAIL_LENGTH; 
        planets_tab[i].trail[idx].x = planets_tab[i].position.x;
        planets_tab[i].trail[idx].y = planets_tab[i].position.y;
        
        if (planets_tab[i].trail_count < TRAIL_LENGTH) {
            planets_tab[i].trail_count++;
        } else {
            planets_tab[i].trail_start = (planets_tab[i].trail_start + 1) % TRAIL_LENGTH;
        }
    }
}

//Simulates the current frame by updating planet properties, calculating accelerations, velocities and positions based on the time step. Also updates the trail of each planet.
void simulate_frame(struct planet *planets_tab, int *num_planets, int sim_speed, 
                    int *frame_count, int SCREEN_WIDTH, int SCREEN_HEIGHT, float *t) {
    if (planets_tab == NULL || num_planets == NULL || *num_planets <= 0) return;
    if (sim_speed == 0) return;
    
    for (int step = 0; step < sim_speed; step++) {
        

        
        //Euler integration:
        acceleration(planets_tab, *num_planets);
        velocity(planets_tab, *num_planets, TIME_STEP);
        position(planets_tab, *num_planets, TIME_STEP);
        

        /*
        //Semi Symplectic Euler integration:
        acceleration(planets_tab, *num_planets);
        for (int i = 0; i < *num_planets; i++) {
            planets_tab[i].velocity.x += planets_tab[i].acceleration.x * TIME_STEP;
            planets_tab[i].velocity.y += planets_tab[i].acceleration.y * TIME_STEP;
            planets_tab[i].position.x += planets_tab[i].velocity.x * TIME_STEP;
            planets_tab[i].position.y += planets_tab[i].velocity.y * TIME_STEP;
        }
        */

        /*
        //Verlet integration:
        verlet_step(planets_tab, *num_planets, TIME_STEP); 
        */
        update_trail(planets_tab, *num_planets);
        update_planets(&planets_tab, num_planets, *frame_count);
        *t += TIME_STEP;
    }
    (*frame_count)++;
}

//Calculates the percentage of total mass that each planet represents and returns an array of these percentages. Useful for the mass distribution graph in the HUD.
float *contribution_mass(struct planet *planets_tab, int num_planets) {
    float total_mass = 0;
    for (int i = 0; i < num_planets; i++) {
        total_mass += planets_tab[i].mass;
    }
    float *percentages = malloc(num_planets * sizeof(float));
    if (percentages == NULL) {
        fprintf(stderr, "Error: failed to allocate percentages array\n");
        return NULL;
    }
    for (int i = 0; i < num_planets; i++) {
        percentages[i] = (int)roundf((planets_tab[i].mass / total_mass) * 100.0f);
        percentages[i] = percentages[i] / 100.0f;
    }
    /*
    for(int i = 0; i < num_planets; i++) {
        printf("Planet '%s' contributes %.2f%% of total mass\n", planets_tab[i].name, percentages[i]);
    }
        */
    return percentages;
}

//Calculates the center of the world by averaging the positions of all  weighed by their mass, returns a Vector2
Vector2 World_center(struct planet *planets_tab, int num_planets) {
    Vector2 center = {0, 0};
    float *mass_percentage = contribution_mass(planets_tab, num_planets);
    for (int i = 0; i < num_planets; i++) {
        center.x += planets_tab[i].position.x * mass_percentage[i];
        center.y += planets_tab[i].position.y * mass_percentage[i];
    }
    center.x /= POSITION_SCALE;
    center.y /= POSITION_SCALE;
    center.x /= num_planets;
    center.y /= num_planets;
    free(mass_percentage);
    return center;
}

//prints all details of all planets in the planets_tab array to the console after updating their values. 
void print_planets(struct planet *planets_tab, int *num_planets, int frame_count, int SCREEN_WIDTH, int SCREEN_HEIGHT) {
    update_planets(&planets_tab, num_planets, frame_count); // We pass 0 for screen dimensions since we only want to update mass/radius and check for unknown types, not remove out-of-bounds planets
    for (int i = 0; i < *num_planets; i++) {  
        printf("frame: %d, Planet %d: Name='%s', Type='%s', Mass=%.2e kg, Radius=%.2e m, Position=(%.2f, %.2f), Velocity=(%.2f, %.2f), Acceleration=(%.2f, %.2f)\n",
               frame_count, i, planets_tab[i].name, planets_tab[i].type, planets_tab[i].mass, planets_tab[i].radius,
               planets_tab[i].position.x, planets_tab[i].position.y,
               planets_tab[i].velocity.x, planets_tab[i].velocity.y,
               planets_tab[i].acceleration.x, planets_tab[i].acceleration.y);
    }
}