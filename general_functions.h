#ifndef GENERAL_FUNCTIONS_H
#define GENERAL_FUNCTIONS_H

struct planet {
    char name[20];
    char type[20];
    float mass;
    float radius;
    float position[2];
    float velocity[2];
    float acceleration[2];
};

float** distance(struct planet *planets_tab, int num_planets);

#endif

#endif