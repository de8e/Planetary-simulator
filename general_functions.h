#ifndef GENERAL_FUNCTIONS_H
#define GENERAL_FUNCTIONS_H

#define TRAIL_LENGTH 400

//Definition of the planet structure.
struct planet {
    char name[20];
    char type[20];
    float mass;             //if missing = 0
    float radius;           //if missing = 0
    float position[2];
    float velocity[2];
    float acceleration[2];
    float trail[TRAIL_LENGTH][2];   // past positions, trail[0] is oldest
    int trail_count;                // how many positions are stored so far
};

/**
 * Calculates the distance between each pair of planets in the planets_tab array and returns it as a 2D array of floats. 
 

 * @param *planet_tab The table of planet structures containing radius and type fields
 * @return a 2D matrix where distances[i][j] is the distance between planet i and j.

 * The distance is calculated using the formula: distance = sqrt((x2 - x1)² + (y2 - y1)²).
 */
float** distance_planets(struct planet *planets_tab, int num_planets);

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
float density_planet(struct planet planet);
 

/**
 * Gives the average density of a celestial body based on its type and mass.

 * @param planet The planet structure containing mass and type fields
 * @return Estimated radius in meters based on mass and type, or 0 if type is unknown.
 * Formulas used :
 * - density = mass / volume 
 * - volume = (4/3) * π * radius³
 * - radius = cbrt((3 * mass) / (4 * 3.14159 * density))
 */
float radius_planet(struct planet planet);
 
/**
 * Gives the average mass of a celestial body based on its type and radius.

 * @param planet The planet structure containing radius and type fields
 * @return Estimated mass in kg based on radius and type, or 0 if type is unknown.
 * Formulas used :
 * - mass = density * volume
 * - volume = (4/3) * π * radius³
 */
float mass_planet(struct planet planet);

/**
 * Updates the array of planet structures by calculating missing radius or mass values based on the type, known values and previous functions. 
 * 
 * @param planets_tab An array of planet structures to update
 * @param num_planets The number of planets in the array
 */

void update_planets(struct planet *planets_tab, int num_planets);
/*Updates the trail for each planet to enable the drawing of planets' trajectories*/
 #endif
