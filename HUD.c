#include "HUD.h" 
#include "raylib.h"
#include <stdio.h>
#include <string.h>
#include "general_functions.h"
#include "motion_trajectory_functions.h"
#include "graphic_functions.h"
#include "utility_functions.h"

// Updates the button's hover state by checking if the mouse cursor is within its rectangle.
void update_button( struct Button* button, struct Vector2 mouse_pos) {
    button->is_hovered = CheckCollisionPointRec(mouse_pos, button->rect);
}

// Returns true if the button is currently hovered and the mouse left button was pressed.
bool is_button_pressed(struct Button button, struct Vector2 mouse_pos, bool mouse_pressed) {
    return (button.is_hovered && mouse_pressed);
}