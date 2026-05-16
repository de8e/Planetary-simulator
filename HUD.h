#ifndef HUD_H
#define HUD_H
#include "HUD.h"
#include "raylib.h"
#include <stdio.h>
#include <string.h>
#include "general_functions.h"
#include "motion_trajectory_functions.h"
#include "graphic_functions.h"
#include "utility_functions.h"      


struct Button{
    Rectangle rect;
    const char* text;
    bool is_hovered;
};

/**
 * checks if the mouse cursor is currently over the button
 * updates the is_hovered field of the button based on whether the mouse position is within the button's rectangle 
 *
 * @param button The button structure containing its rectangle and hover state
 * @param mouse_pos The current position of the mouse cursor as a Vector2
 * 
 */
void update_button(struct Button* button, struct Vector2 mouse_pos);

/**
 * determines if the button is currently being clicked by checking if the mouse is hovering over it and if the mouse button is pressed.
 *
 * @param button The button structure containing its hover state
 * @param mouse_pos The current position of the mouse cursor as a Vector2
 * @param mouse_pressed A boolean indicating whether the mouse button is currently pressed
 * @return true if the button is being clicked, false otherwise
 */
bool is_button_pressed(struct Button button, struct Vector2 mouse_pos, bool mouse_pressed);

/**
 * Handles user input for controlling the simulation speed. 
 * Space bar toggles pause/resume, right arrow increases speed, left arrow decreases speed.
 *
 * @param sim_speed Pointer to the current simulation speed multiplier (0 = paused, 1 = normal, etc.)
 * @param last_speed Pointer to store the last non-zero speed for resuming after pause
 * @param mouse_pos The current position of the mouse cursor as a Vector2
 * @param mouse_pressed A boolean indicating whether the mouse button is currently pressed
 * @param pause The Button struct for the pause button (not used in current implementation but can be extended for GUI controls)
 * @param speed_1x The Button struct for the 1x speed button
 * @param speed_2x The Button struct for the 2x speed button
 * @param speed_4x The Button struct for the 4x speed button
 * @param speed_10x The Button struct for the 10x speed button
 */
void sim_speed_control(int *sim_speed, int *last_speed, struct Vector2 mouse_pos, bool mouse_pressed, struct Button pause, struct Button speed_1x, struct Button speed_2x, struct Button speed_4x, struct Button speed_10x);

/**
 * zooms the camera based on mouse wheel input, keeping the world position under the cursor fixed.
 *
 * @param camera Pointer to the Camera2D structure representing the current view
 * @param mouseCurrentPos The current position of the mouse cursor in screen coordinates as a Vector2
 * @param wheel The amount of mouse wheel movement (positive for zoom in, negative for zoom out)
 */
void zoom_control(Camera2D *camera, Vector2 mouseCurrentPos, float wheel);

/**
 * cameras target is changed to create a panning effect with the same speed in all zooms 
 * the mouse left button is held down to pan 
 *
 * @param camera Pointer to the Camera2D structure representing the current view
 * @param mouseCurrentPos The current position of the mouse cursor in screen coordinates as a Vector2
 * @param mousePrevPos Pointer to the previous position of the mouse cursor, used to calculate movement delta
 * @param isMouseDown A boolean indicating whether the left mouse button is currently held down
 */
void pan(Camera2D *camera, Vector2 mouseCurrentPos, Vector2 *mousePrevPos, bool isMouseDown);

/**
 * Draws all the buttons for simulation control speed, 
 *
 * @param t The current simulation time in seconds
 * @param sim_speed The current simulation speed multiplier (0 = paused, 1 = normal, etc.)
 * @param pause The Button struct for the pause button
 * @param speed_1x The Button struct for the 1x speed button
 * @param speed_2x The Button struct for the 2x speed button
 * @param speed_4x The Button struct for the 4x speed button
 * @param speed_10x The Button struct for the 10x speed button
 */
void draw_text_during_simulation(float t, int sim_speed, struct Button pause, struct Button speed_1x, struct Button speed_2x, struct Button speed_4x, struct Button speed_10x);



#endif