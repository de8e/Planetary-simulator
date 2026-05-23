#ifndef GENERAL_FUNCTIONS_H
#define GENERAL_FUNCTIONS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "raylib.h"

#define TRAIL_LENGTH 400
#define TIME_STEP 43200.0f // half a day in seconds, a day is 86400 seconds
#define TOTAL_TIME 3.15e8f // 10 years in seconds
#define POSITION_SCALE 8e8f// 1 pixel = POSITION_SCALE meters, sized so Mars's full orbit fits the 720px screen height
#define RADIUS_SCALE 5e7f// 1e7f planet radii are scaled separately so the Sun (7e8 m) appears as ~15 pixels
#define MIN_DRAW_RADIUS 5




/**
 * Represents a celestial body in the simulation.
 * All physical quantities use SI units (kg, m, m/s, m/s²).
 * If mass or radius is unknown at initialisation, set it to 0 and
 * update_planets() will compute the missing value from the other.
 */
struct planet {
    bool is_hovered;
    char name[20];
    char type[20];
    float mass;                        // kg  (0 = unknown, filled by update_planets)
    float radius;                      // m   (0 = unknown, filled by update_planets)
    Vector2 position;                  // m   {x, y}
    Vector2 velocity;                  // m/s {vx, vy}
    Vector2 acceleration;              // m/s² {ax, ay}
    Vector2 trail[TRAIL_LENGTH];       // past positions, trail[0] is oldest
    int trail_count;                   // how many positions are stored so far
    int trail_start;                   // index of the oldest position in the trail
    Vector2 previous_position;             // m   {x, y} position in the previous frame
};

/**
 * Calculates the Euclidean distance between every pair of planets and
 * returns the result as a 2D dynamically allocated matrix.
 *
 * @param *planets_tab The table of planet structures
 * @param num_planets The number of planets in the array
 *
 * Formula used:
 * distance = sqrt((x2 - x1)² + (y2 - y1)²)
 *
 * @return A 2D matrix where distances[i][j] is the distance in meters
 *         between planet i and planet j. The caller is responsible for
 *         freeing each row and then the matrix itself.
 *         Returns NULL on allocation failure.
 */
float** distance_planets(struct planet *planets_tab, int num_planets);

/**
 * Returns the average density of a celestial body based on its type.
 *
 * @param planet The planet structure containing a type field
 *
 * Density values used:
 * - Star:        1,410 kg/m³  (similar to the Sun)
 * - Rock Planet: 3,900 kg/m³  (like Mars/Venus)
 * - Gas Giant:   1,330 kg/m³  (like Jupiter)
 * - Asteroid:    2,000 kg/m³  (typical carbonaceous asteroid)
 *
 * @return Average density in kg/m³, or 0 if the type is unknown.
 */
float density_planet(struct planet planet);

/**
 * Estimates the radius of a planet from its mass and type.
 *
 * @param planet The planet structure containing mass and type fields
 *
 * Formulas used:
 * - density = mass / volume
 * - volume  = (4/3) * π * radius³
 * - radius  = cbrt((3 * mass) / (4 * π * density))
 *
 * @return Estimated radius in meters, or 0 if the type is unknown.
 */
float radius_planet(struct planet planet);

/**
 * Estimates the mass of a planet from its radius and type.
 *
 * @param planet The planet structure containing radius and type fields
 *
 * Formulas used:
 * - volume = (4/3) * π * radius³
 * - mass   = density * volume
 *
 * @return Estimated mass in kg, or 0 if the type is unknown.
 */
float mass_planet(struct planet planet);

/**
 * Completes each planet in the array by computing whichever of mass or
 * radius is missing (set to 0 at initialisation).
 * Also prints a warning for planets whose type is unrecognised.
 * checks if any planet has moved out of bounds (beyond 5 times the screen height in either direction) and deletes it from the simulation, printing a message with the frame
 * only uses realloc if there are still planets in the universe;
 * @param **planets_tab The table of planet structures to update
 * @param *num_planets The number of planets in the array
 * @param frame_count The current frame number for logging purposes
 * @param SCREEN_HEIGHT The height of the screen for boundary checking
 * @param SCREEN_WIDTH The width of the screen for boundary checking
 */
void update_planets(struct planet **planets_tab, int *num_planets, int frame_count);

/**
 * Updates the current position of each planet to its trail array.
 * While the trail has fewer than TRAIL_LENGTH points, positions are added at the end.
 * Once the trail is full, the oldest point point is overwritten and the new oldest point will still be at start index,
 * point and the new position is written at the last slot.
 *
 * @param *planets_tab The table of planet structures to update
 * @param num_planets The number of planets in the array
 */
void update_trail(struct planet *planets_tab, int num_planets);

/**
 * Advances the simulation by one time step, updating all planets' accelerations, velocities and positions, then checking for collisions and out-of-bounds planets.
 * @param *planets_tab The table of planet structures to update
 * @param num_planets The number of planets in the array
 * @param sim_speed The current simulation speed multiplier (0 for pause, 1 for normal, etc.)
 * @param *frame_count Pointer to the current frame count, incremented by this function
 * @param SCREEN_WIDTH The width of the screen for boundary checking
 * @param SCREEN_HEIGHT The height of the screen for boundary checking
 * @param *t Pointer to the current simulation time in seconds, incremented by this function based on TIME_STEP
 */
void simulate_frame(struct planet *planets_tab, int *num_planets, int sim_speed, int *frame_count, int SCREEN_WIDTH, int SCREEN_HEIGHT, float *t);

/**
 * Calculates the percentage of the total mass of the system that each planet represents.
 * @param *planets_tab The table of planet structures to analyze
 * @param num_planets The number of planets in the array
 * @return An array of integers where each element is the percentage of total mass for each planet 
 */
float *contribution_mass(struct planet *planets_tab, int num_planets);

/**
 * Calculates the center of the world by averaging the positions of all planets.
 *
 * @param *planets_tab The table of planet structures
 * @param num_planets The number of planets in the array
 *
 * Formula used:
 * center_x = (sum of all planet x positions) / num_planets
 * center_y = (sum of all planet y positions) / num_planets
 *
 * @return A Vector2 containing the world center coordinates in meters.
 */
Vector2 World_center(struct planet *planets_tab, int num_planets);

/**
 * Prints the details of each planet to the console.
 * Fields printed: name, type, mass, radius, position, velocity and acceleration.
 *
 * @param *planets_tab The table of planet structures
 * @param *num_planets The number of planets in the array
 * @param frame_count The current frame number for logging purposes
 * @param SCREEN_WIDTH The width of the screen for boundary checking
 * @param SCREEN_HEIGHT The height of the screen for boundary checking
 *
 * Output format (one line per planet):
 * Planet 0: Name='Sun', Type='Star', Mass=1.00e+30 kg, Radius=7.00e+08 m,
 *           Position=(0.00, 0.00), Velocity=(0.00, 0.00), Acceleration=(0.00, 0.00)
 */
void print_planets(struct planet *planets_tab, int *num_planets, int frame_count, int SCREEN_WIDTH, int SCREEN_HEIGHT);






#endif
