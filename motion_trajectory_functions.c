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

    for (int i = 0; i < num_planets; i++) {
        planets_tab[i].acceleration[0] = 0.0f;
        planets_tab[i].acceleration[1] = 0.0f;
    }

    for (int i = 0; i < num_planets; i++) {
        for (int j = 0; j < num_planets; j++) {
            if (i == j) {
                continue;
            }

            float dx = planets_tab[j].position[0] - planets_tab[i].position[0];
            float dy = planets_tab[j].position[1] - planets_tab[i].position[1];

            float r2 = dx * dx + dy * dy;

            if (r2 == 0.0f) {
                continue;
            }

            float r = sqrtf(r2);

            float factor = G * planets_tab[j].mass / (r * r * r);

            planets_tab[i].acceleration[0] += factor * dx;
            planets_tab[i].acceleration[1] += factor * dy;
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
        planets_tab[i].velocity[0] += planets_tab[i].acceleration[0] * dt;
        planets_tab[i].velocity[1] += planets_tab[i].acceleration[1] * dt;
    }
    return EXIT_SUCCESS;
}

//Updates the position of each planet based on its velocity and the time step dt using the formula: position += velocity * dt.
int position(struct planet *planets_tab, int num_planets, float dt){
    if (planets_tab == NULL || num_planets <= 0) {
        return EXIT_FAILURE;
    }

    for (int i = 0; i < num_planets; i++) {
        planets_tab[i].position[0] += planets_tab[i].velocity[0] * dt;
        planets_tab[i].position[1] += planets_tab[i].velocity[1] * dt;
    }
    return EXIT_SUCCESS;
}