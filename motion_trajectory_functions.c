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
    float **distances = distance_planets(planets_tab, num_planets);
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

            else if( j < i ){
                r = distances[i][j];
            }
            else {
                r = distances[j][i];
            }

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