#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "general_functions.h"
#include "utility_functions.h"


//prints all details of all planets in the planets_tab array to the console after updating their values. 
void print_planets(struct planet *planets_tab, int *num_planets, int frame_count, int SCREEN_WIDTH, int SCREEN_HEIGHT) {
    update_planets(&planets_tab, num_planets, frame_count, SCREEN_WIDTH, SCREEN_HEIGHT); // We pass 0 for screen dimensions since we only want to update mass/radius and check for unknown types, not remove out-of-bounds planets
    for (int i = 0; i < *num_planets; i++) {  
        printf("frame: %d, Planet %d: Name='%s', Type='%s', Mass=%.2e kg, Radius=%.2e m, Position=(%.2f, %.2f), Velocity=(%.2f, %.2f), Acceleration=(%.2f, %.2f)\n",
               frame_count, i, planets_tab[i].name, planets_tab[i].type, planets_tab[i].mass, planets_tab[i].radius,
               planets_tab[i].position.x, planets_tab[i].position.y,
               planets_tab[i].velocity.x, planets_tab[i].velocity.y,
               planets_tab[i].acceleration.x, planets_tab[i].acceleration.y);
    }
}



