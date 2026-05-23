#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "general_functions.h"
#include "motion_trajectory_functions.h"

const float G = 6.67430e-11f;

//Calculates the acceleration of each planet due to the gravitational forces from all other planets using Newton's law of universal gravitation.
int acceleration(struct planet *planets_tab, int num_planets){
    if (planets_tab == NULL || num_planets <= 0) {
        return EXIT_FAILURE;
    }
    //float **distances = distance_planets(planets_tab, num_planets);
    for (int i = 0; i < num_planets; i++) {
        planets_tab[i].acceleration.x = 0.0f;
        planets_tab[i].acceleration.y = 0.0f;
    }

    for (int i = 0; i < num_planets; i++) {
        for (int j = 0; j < num_planets; j++) {
            float dx = planets_tab[j].position.x - planets_tab[i].position.x;
            float dy = planets_tab[j].position.y - planets_tab[i].position.y;
            float r =0.0f;
            if (i == j) {
                continue;
            }
            r = sqrtf(dx * dx + dy * dy);
            float factor = G * planets_tab[j].mass / (r * r * r);

            planets_tab[i].acceleration.x += factor * dx;
            planets_tab[i].acceleration.y += factor * dy;
        }
    }
    return EXIT_SUCCESS;
}

//Updates the velocity of each planet based on its acceleration and the time step dt using the formula: velocity += acceleration * dt.
int velocity(struct planet *planets_tab, int num_planets, float dt){
    if (planets_tab == NULL || num_planets <= 0) {
        return EXIT_FAILURE;
    }

    for (int i = 0; i < num_planets; i++) {
        planets_tab[i].velocity.x += planets_tab[i].acceleration.x * dt;
        planets_tab[i].velocity.y += planets_tab[i].acceleration.y * dt;
    }
    return EXIT_SUCCESS;
}

//Updates the position of each planet based on its velocity and the time step dt using the formula: position += velocity * dt.
int position(struct planet *planets_tab, int num_planets, float dt){
    if (planets_tab == NULL || num_planets <= 0) {
        return EXIT_FAILURE;
    }

    for (int i = 0; i < num_planets; i++) {
        planets_tab[i].position.x += planets_tab[i].velocity.x * dt;
        planets_tab[i].position.y += planets_tab[i].velocity.y * dt;
    }
    return EXIT_SUCCESS;
}

// Initialisation (à faire une fois au début)
void init_verlet(struct planet *planets_tab, int num_planets, float dt) {
    for (int i = 0; i < num_planets; i++) {
        planets_tab[i].velocity.x += planets_tab[i].acceleration.x * dt;
        planets_tab[i].velocity.y += planets_tab[i].acceleration.y * dt;
        planets_tab[i].position.x += planets_tab[i].velocity.x * dt;
        planets_tab[i].position.y += planets_tab[i].velocity.y * dt;
        
        planets_tab[i].previous_position.x = planets_tab[i].position.x - planets_tab[i].velocity.x * dt;
        planets_tab[i].previous_position.y = planets_tab[i].position.y - planets_tab[i].velocity.y * dt;
    }
}

// Verlet integration step: position(t+dt) = 2*position(t) - position(t-dt) + acceleration(t)*dt^2
int verlet_step(struct planet *planets_tab, int num_planets, float dt) {
    if (planets_tab == NULL || num_planets <= 0) {
        return EXIT_FAILURE;
    }
    
    acceleration(planets_tab, num_planets);
    
    for (int i = 0; i < num_planets; i++) {
        Vector2 current_pos = planets_tab[i].position;
        
        planets_tab[i].position.x = 2.0f * current_pos.x - planets_tab[i].previous_position.x 
                                   + planets_tab[i].acceleration.x * dt * dt;
        planets_tab[i].position.y = 2.0f * current_pos.y - planets_tab[i].previous_position.y 
                                   + planets_tab[i].acceleration.y * dt * dt;
        
        planets_tab[i].previous_position = current_pos;
        
        planets_tab[i].velocity.x = (planets_tab[i].position.x - planets_tab[i].previous_position.x) / dt;
        planets_tab[i].velocity.y = (planets_tab[i].position.y - planets_tab[i].previous_position.y) / dt;
    }
    
    return EXIT_SUCCESS;
}