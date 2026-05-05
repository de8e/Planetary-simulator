#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "general_functions.h"

void print_planets(struct planet *planets_tab, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: Name='%s', Type='%s', Mass=%.2e kg, Radius=%.2e m, Position=(%.2f, %.2f), Velocity=(%.2f, %.2f), Acceleration=(%.2f, %.2f)\n",
               i, planets_tab[i].name, planets_tab[i].type, planets_tab[i].mass, planets_tab[i].radius,
               planets_tab[i].position[0], planets_tab[i].position[1],
               planets_tab[i].velocity[0], planets_tab[i].velocity[1],
               planets_tab[i].acceleration[0], planets_tab[i].acceleration[1]);
    }
}



