#ifndef HUD_H
#define HUD_H
#include "HUD.h"
#include "raylib.h"
#include <stdio.h>
#include <string.h>
#include "general_functions.h"
#include "motion_trajectory_functions.h"
#include "graphic_functions.h"
      



struct Button{
    Rectangle rect;
    const char* text;
    bool is_hovered;
};

#define MENU_LIST_VISIBLE 8
#define MENU_LIST_HEIGHT  (20 + MENU_LIST_VISIBLE * 16)

struct Menu {
    Rectangle     panel;            // screen rectangle of the menu panel
    char          name_input[20];   // name being typed for the new body
    int           type_index;       // index into BODY_TYPES (0-3)
    bool          input_is_mass;    // true = user typed mass, false = typed radius
    char          value_input[20];  // the number being typed (mass or radius)
    int           active_field;     // 0=none, 1=name, 2=value, 3=pos_x, 4=pos_y, 5=vel_x, 6=vel_y
    char          computed_display[40]; // shows the auto-computed mass or radius
    char          pos_x_input[20];  // initial x position in metres
    char          pos_y_input[20];  // initial y position in metres
    char          vel_x_input[20];  // initial x velocity in m/s
    char          vel_y_input[20];  // initial y velocity in m/s
    int           list_scroll;      // index of first visible planet in the list
    struct Button add_body;
    struct Button delete_selected;
    struct Button stop_sim;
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
 * @param play The Button struct for the play button
 * @param pause The Button struct for the pause button 
 * @param speed_1x The Button struct for the 1x speed button
 * @param speed_2x The Button struct for the 2x speed button
 * @param speed_4x The Button struct for the 4x speed button
 * @param speed_10x The Button struct for the 10x speed button
 */
void sim_speed_control(int *sim_speed, int *last_speed, struct Vector2 mouse_pos, bool mouse_pressed,  struct Button play, struct Button pause, struct Button speed_1x, struct Button speed_2x, struct Button speed_4x, struct Button speed_10x);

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
 * @param planets_tab The array of planet structures containing their positions
 * @param num_planets The number of planets in the array
 * @param camera Pointer to the Camera2D structure representing the current view
 * @param mouseCurrentPos The current position of the mouse cursor in screen coordinates as a Vector2
 * @param mousePrevPos Pointer to the previous position of the mouse cursor, used to calculate movement delta
 * @param isMouseDown A boolean indicating whether the left mouse button is currently held down
 * @param isClicking A boolean indicating whether the camera should currently be panning (true if left mouse button is held down and no planet is hovered)
 */
void pan(struct planet *planets_tab, int num_planets, Camera2D *camera, Vector2 mouseCurrentPos, Vector2 *mousePrevPos, bool isClicking);

/**
 * Draws all the buttons for simulation control speed, 
 *
 * @param t The current simulation time in seconds
 * @param sim_speed The current simulation speed multiplier (0 = paused, 1 = normal, etc.)
 * @param play The Button struct for the play button
 * @param pause The Button struct for the pause button
 * @param speed_1x The Button struct for the 1x speed button
 * @param speed_2x The Button struct for the 2x speed button
 * @param speed_4x The Button struct for the 4x speed button
 * @param speed_10x The Button struct for the 10x speed button
 */
void draw_text_during_simulation(float t, int sim_speed, struct Button play, struct Button pause, struct Button speed_1x, struct Button speed_2x, struct Button speed_4x, struct Button speed_10x);

/**
 *checks if the mouse cursor is currently over the planet
 * updates the is_hovered field of said planet based on whether the mouse position is in its circle
 *
 * @param planet pointer to The planet structure containing its position, radius and hover state
 * @param mouse_pos The current position of the mouse cursor as a Vector2
 * @param SCREEN_WIDTH The width of the screen in pixels
 * @param SCREEN_HEIGHT The height of the screen in pixels
 */
void update_planet_hover_state(struct planet *planet, Vector2 mouse_pos, int SCREEN_WIDTH, int SCREEN_HEIGHT, Camera2D camera);

/**
 * Checks if any planet is hovered 
 *
 * @param planets_tab The array of planet structures containing their position, radius and hover state
 * @param num_planets The number of planets in the array
 * @return A boolean indicating whether any planet is hovered
 */
bool is_any_planet_hovered(struct planet *planets_tab, int num_planets);

/**
 * Checks if the planet is hovered and the left mouse button is pressed
 *
 * @param planet pointer to The planet structure containing its position, radius and hover state
 * @param mouse_pos The current position of the mouse cursor as a Vector2
 * @param mouse_pressed A boolean indicating whether the mouse button is currently pressed
 * @return A boolean indicating whether the planet is both hovered and pressed
 */
bool is_planet_pressed(struct planet *planet, struct Vector2 mouse_pos, bool mouse_pressed);

/**
 * Adjusts the camera's target to follow a specific planet, centering it in the view.
 * The camera will only follow the planet if the mouse is not currently pressed, allowing for manual panning when desired.
 *
 * @param camera Pointer to the Camera2D structure representing the current view
 * @param planets_tab The array of planet structures containing their positions
 * @param num_planets The number of planets in the array
 * @param mouse_pressed A boolean indicating whether the mouse button is currently pressed (if true, camera will not follow)
 * @param SCREEN_WIDTH The width of the screen in pixels
 * @param SCREEN_HEIGHT The height of the screen in pixels
 * @param followed_planet_index Pointer to an integer that stores the index of the currently followed planet (-1 if none)
 */
void follow_planet_with_camera(Camera2D *camera, struct planet *planets_tab, int num_planets, bool mouse_pressed, int SCREEN_WIDTH, int SCREEN_HEIGHT, int *followed_planet_index);

/**
 * Draws the menu panel on the screen to add or delet planets and control the simulation.
 *
 * @param menu The Menu structure containing the panel rectangle, input fields, and buttons to be drawn
 * @param SCREEN_WIDTH The width of the screen in pixels, used to position the menu panel on the right side of the screen
 */
void draw_menu_panel(struct Menu menu, int SCREEN_WIDTH, char **body_types, int num_types, struct planet *planets_tab, int num_planets, int followed_planet_index);
void update_menu_list_scroll(struct Menu *menu, Vector2 mouse_pos, float wheel, int SCREEN_WIDTH, int num_planets);

void update_menu_focus(struct Menu *menu, Vector2 mouse_pos, bool mouse_pressed, int SCREEN_WIDTH, int num_planets);
void update_menu_typing(struct Menu *menu);
void update_menu_type(struct Menu *menu, Vector2 mouse_pos, bool mouse_pressed, int SCREEN_WIDTH, int num_types, int num_planets);
void update_menu_compute(struct Menu *menu, Vector2 mouse_pos, bool mouse_pressed, int SCREEN_WIDTH, char **body_types, int num_planets);
void menu_add_body(struct Menu *menu, struct planet **planets_tab, int *num_planets, Vector2 mouse_pos, bool mouse_pressed, int SCREEN_WIDTH, char **body_types, const char *planet_file);
void menu_delete_selected(struct Menu *menu, struct planet **planets_tab, int *num_planets, Vector2 mouse_pos, bool mouse_pressed, int SCREEN_WIDTH, int *followed_planet_index);
bool menu_stop_sim(struct Menu *menu, Vector2 mouse_pos, bool mouse_pressed, int SCREEN_WIDTH, int num_planets);

#endif