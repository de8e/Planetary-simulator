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

//Controls the simulation speed based on user input mouse or button clicks 
void sim_speed_control(int *sim_speed, int *last_speed, struct Vector2 mouse_pos, bool mouse_pressed, struct Button pause, struct Button speed_1x, struct Button speed_2x, struct Button speed_4x, struct Button speed_10x) {
    if (IsKeyPressed(KEY_SPACE)) {
            if (*sim_speed == 0) {
                // Unpause - restore last speed
                *sim_speed = *last_speed;
                printf("Resumed at %dx speed\n", *sim_speed);
            } else {
                // Pause - remember current speed
                *last_speed = *sim_speed;
                *sim_speed = 0;
                printf("Simulation paused (space bar)\n");
            }
        }
    if (IsKeyPressed(KEY_RIGHT)) {
        if(*sim_speed == 0) {
            *sim_speed = 1;
        }
        else if ( *sim_speed == 1) {
            *sim_speed = 2;
        }
        else if (*sim_speed == 2) {
            *sim_speed = 4;
        }
        else if (*sim_speed == 4) {
            *sim_speed = 10;
        }
        printf("Speed set to %dx (right arrow)\n", *sim_speed);
    }
    if (IsKeyPressed(KEY_LEFT)) {
        if(*sim_speed == 10) {
            *sim_speed = 4;
        }
        else if (*sim_speed == 4) {
            *sim_speed = 2;
        }
        else if (*sim_speed == 2) {
            *sim_speed = 1;
        }
        else if (*sim_speed == 1) {
            *sim_speed = 0;
        }
        printf("Speed set to %dx (left arrow)\n", *sim_speed);
    }
    update_button(&pause, mouse_pos);
    update_button(&speed_1x, mouse_pos);
    update_button(&speed_2x, mouse_pos);
    update_button(&speed_4x, mouse_pos);
    update_button(&speed_10x, mouse_pos);
    
    if (is_button_pressed(pause, mouse_pos, mouse_pressed)) {
        *sim_speed = 0;
        printf("Simulation paused\n");
    }
    if (is_button_pressed(speed_1x, mouse_pos, mouse_pressed)) {
        *sim_speed = 1;
        printf("Speed set to 1x\n");
    }
    if (is_button_pressed(speed_2x, mouse_pos, mouse_pressed)) {
        *sim_speed = 2;
        printf("Speed set to 2x\n");
    }
    if (is_button_pressed(speed_4x, mouse_pos, mouse_pressed)) {
        *sim_speed = 4;
        printf("Speed set to 4x\n");
    }
    if (is_button_pressed(speed_10x, mouse_pos, mouse_pressed)) {
        *sim_speed = 10;
        printf("Speed set to 10x\n");
    }
}

//zooms the camera based on the mouse wheel on the world potistion of the cursor 
void zoom_control(Camera2D *camera, Vector2 mouseCurrentPos, float wheel) {
    if (wheel != 0) {
        Vector2 mouseWorldPosBefore = GetScreenToWorld2D(mouseCurrentPos, *camera);
        camera->zoom += wheel * 0.1f;
        if (camera->zoom < 0.1f) camera->zoom = 0.1f;
        if (camera->zoom > 10.0f) camera->zoom = 10.0f;
        Vector2 mouseWorldPosAfter = GetScreenToWorld2D(mouseCurrentPos, *camera);
        camera->target.x += (mouseWorldPosBefore.x - mouseWorldPosAfter.x);
        camera->target.y += (mouseWorldPosBefore.y - mouseWorldPosAfter.y);
    }
}

//when left ,ouse button is held down
//the camera pans by the delta of the mouse movement before and after divided by zoom to hav ethe same panning speed
void pan(Camera2D *camera, Vector2 mouseCurrentPos, Vector2 *mousePrevPos, bool isPanning) {
    if (isPanning) {
        Vector2 delta = { 
            mouseCurrentPos.x - (*mousePrevPos).x, 
            mouseCurrentPos.y - (*mousePrevPos).y 
        };
        camera->target.x -= delta.x / camera->zoom;
        camera->target.y -= delta.y / camera->zoom;
    }
    *mousePrevPos = mouseCurrentPos;
}