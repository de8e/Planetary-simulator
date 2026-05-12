#include "HUD.h" 
#include "raylib.h"
#include <stdio.h>
#include <string.h>
#include "general_functions.h"
#include "motion_trajectory_functions.h"
#include "graphic_functions.h"
#include "utility_functions.h"

void update_button( struct Button* button, struct Vector2 mouse_pos) {
    button->is_hovered = CheckCollisionPointRec(mouse_pos, button->rect);
}

bool is_button_pressed(struct Button button, struct Vector2 mouse_pos, bool mouse_pressed) {
    return (button.is_hovered && mouse_pressed);
}