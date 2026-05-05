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

/**
 * Gives the average density of a celestial body based on its type.
 * 
 * @param planet The planet structure containing a type field
 * @return Average density in kg/m³ of said type, or 0 if type is unknown.
 * 
 * Density values used:
 * - Star:       1,410 kg/m³ (similar to Sun)
 * - Rock Planet: 3,900 kg/m³ (like Mars/Venus)
 * - Gas Giant:   1,330 kg/m³ (like Jupiter)
 * - Asteroid:    2,000 kg/m³ (typical carbonaceous asteroid)
 * 
 */
float density(struct planet planet);
 
#endif
