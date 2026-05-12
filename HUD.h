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

#endif