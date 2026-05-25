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
void sim_speed_control(int *sim_speed, int *last_speed, struct Vector2 mouse_pos, bool mouse_pressed, int active_field, struct Button play, struct Button pause, struct Button speed_1x, struct Button speed_2x, struct Button speed_4x, struct Button speed_10x);

/**
 * zooms the camera based on mouse wheel input, keeping the world position under the cursor fixed.
 *
 * @param camera Pointer to the Camera2D structure representing the current view
 * @param mouseCurrentPos The current position of the mouse cursor in screen coordinates as a Vector2
 * @param wheel The amount of mouse wheel movement (positive for zoom in, negative for zoom out)
 * @param mouse_over_menu A boolean indicating whether the mouse cursor is over the menu
 */
void zoom_control(Camera2D *camera, Vector2 mouseCurrentPos, float wheel, bool mouse_over_menu);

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
 * @param mouse_over_menu A boolean indicating whether the mouse cursor is over the menu
 */
void pan(struct planet *planets_tab, int num_planets, Camera2D *camera, Vector2 mouseCurrentPos, Vector2 *mousePrevPos, bool isClicking, bool mouse_over_menu);

/**zooms and pans if the mouse is not on the menu
* @param planets_tab The array of planet structures containing their positions
 * @param num_planets The number of planets in the array
 * @param camera Pointer to the Camera2D structure representing the current view
 * @param mouseCurrentPos The current position of the mouse cursor in screen coordinates as a Vector2
 * @param mousePrevPos Pointer to the previous position of the mouse cursor, used to calculate movement delta
 * @param isMouseDown A boolean indicating whether the left mouse button is currently held down
 * @param isClicking A boolean indicating whether the camera should currently be panning (true if left mouse button is held down and no planet is hovered)
 * @param mouse_over_menu A boolean indicating whether the mouse cursor is over the menu
 */
void pan_zoom_control(struct planet *planets_tab, int num_planets,Camera2D *camera, Vector2 mouseCurrentPos, Vector2 *mousePrevPos, float wheel, bool isClicking, bool mouse_over_menu);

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

/** 
 * scrolls the planet list 
 * updates the active input field in the menu based on where the user is typing and stores the typed characters in the corresponding input string
 *
 * @param menu Pointer to the Menu structure containing the active field and input strings
 * @param mouse_pos The current position of the mouse cursor as a Vector2
 * @param wheel The amount of mouse wheel movement (positive for scroll up, negative for scroll down)
 * @param SCREEN_WIDTH The width of the screen in pixels, used to determine if the mouse is over the planet list area
 * @param num_planets The number of planets in the simulation, used to calculate the maximum scroll limit for the planet list
 *
 */
void update_menu_list_scroll(struct Menu *menu, Vector2 mouse_pos, float wheel, int SCREEN_WIDTH, int num_planets);

/** Checks if the mouse cursor is currently over the menu panel area to prevent interactions with the simulation when using the menu.
 * @param menu Pointer to the Menu structure containing the active field and input strings
 * @param mouse_pos The current position of the mouse cursor as a Vector2
 * @param SCREEN_WIDTH The width of the screen in pixels, used to determine the position of the menu panel
 */
bool is_mouse_over_menu(const struct Menu *menu, Vector2 mouse_pos, int SCREEN_WIDTH);

/** updates the focus of the menu panel based on the mouse position and button presses.
 *
 * @param menu Pointer to the Menu structure containing the panel rectangle, input fields, and buttons to be drawn
 * @param mouse_pos The current position of the mouse cursor as a Vector2
 * @param mouse_pressed A boolean indicating whether the mouse button is currently pressed
 * @param SCREEN_WIDTH The width of the screen in pixels, used to position the menu panel on the right side of the screen
 * @param num_planets The number of planets in the simulation, used to determine the position of the input fields and buttons within the menu panel
 */
void update_menu_focus(struct Menu *menu, Vector2 mouse_pos, bool mouse_pressed, int SCREEN_WIDTH, int num_planets);

/** Handles user input for typing in the menu's input fields. 
 * Updates the active input field based on where the user is typing and stores the typed characters in the corresponding input string.
 *
 * @param menu Pointer to the Menu structure containing the active field and input strings
 */
void update_menu_typing(struct Menu *menu);

/** Handles user clicking on the type field to change the type of the planet being added. 
 * Cycles through the available body types when the type field is clicked.
 *
 * @param menu Pointer to the Menu structure containing the type index and menu layout
 * @param mouse_pos The current position of the mouse cursor as a Vector2
 * @param mouse_pressed A boolean indicating whether the mouse button is currently pressed
 * @param SCREEN_WIDTH The width of the screen in pixels, used to determine the position of the type field within the menu panel
 * @param num_types The total number of available body types, used to cycle through the types correctly
 * @param num_planets The number of planets in the simulation, used to determine the position of the type field within the menu panel
 */
void update_menu_type(struct Menu *menu, Vector2 mouse_pos, bool mouse_pressed, int SCREEN_WIDTH, int num_types, int num_planets);

/** Handles user clicking on the mass/radius label to switch between inputting mass or radius and updates the computed display accordingly. 
 * When the label is clicked, it toggles between mass and radius input modes and clears the current value input. It also computes and displays the corresponding radius or mass based on the current input and selected body type.
 *
 * @param menu Pointer to the Menu structure containing the input mode, value input, computed display, and menu layout
 * @param mouse_pos The current position of the mouse cursor as a Vector2
 * @param mouse_pressed A boolean indicating whether the mouse button is currently pressed
 * @param SCREEN_WIDTH The width of the screen in pixels, used to determine the position of the label within the menu panel
 * @param body_types An array of strings representing the different body types available in the simulation, used to compute mass or radius based on type
 * @param num_planets The number of planets in the simulation, used to determine the position of the label within the menu panel
 */
void update_menu_compute(struct Menu *menu, Vector2 mouse_pos, bool mouse_pressed, int SCREEN_WIDTH, char **body_types, int num_planets);

/** Handles user clicking the add body button and adds the body to the simulation if all required fields are filled out, also appends the new body to the input file. 
 * When the add body button is clicked, it checks if all required input fields are filled. If they are, it creates a new planet with the specified properties, adds it to the planets array, and appends its details to the input file. It then clears the input fields for the next entry.
 *
 * @param menu Pointer to the Menu structure containing the input fields, buttons, and menu layout
 * @param planets_tab Pointer to the array of planet structures representing the current planets in the simulation
 * @param num_planets Pointer to the integer storing the current number of planets in the simulation, used to add a new planet and update the count
 * @param mouse_pos The current position of the mouse cursor as a Vector2
 * @param mouse_pressed A boolean indicating whether the mouse button is currently pressed
 * @param SCREEN_WIDTH The width of the screen in pixels, used to determine the position of the add body button within the menu panel
 * @param body_types An array of strings representing the different body types available in the simulation, used to set the type of the new planet
 * @param planet_file The file path to the input file where planet details are stored, used to append new planet information
 */
void menu_add_body(struct Menu *menu, struct planet **planets_tab, int *num_planets, Vector2 mouse_pos, bool mouse_pressed, int SCREEN_WIDTH, char **body_types, const char *planet_file);

/** Handles user clicking the delete body button and deletes the selected body from the simulation, also updates the input file by rewriting it without the deleted body. 
 * When the delete button is clicked, it checks if a planet is currently selected (hovered). If so, it removes that planet from the planets array, updates the count, and rewrites the input file to reflect the deletion. It also updates the followed planet index if necessary.
 *
 * @param menu Pointer to the Menu structure containing the buttons and menu layout
 * @param planets_tab Pointer to the array of planet structures representing the current planets in the simulation, used to remove the selected planet
 * @param num_planets Pointer to the integer storing the current number of planets in the simulation, used to update the count after deletion
 * @param mouse_pos The current position of the mouse cursor as a Vector2
 * @param mouse_pressed A boolean indicating whether the mouse button is currently pressed
 * @param SCREEN_WIDTH The width of the screen in pixels, used to determine the position of the delete button within the menu panel
 * @param followed_planet_index Pointer to an integer that stores the index of the currently followed planet, used to update it if the followed planet is deleted
 */
void menu_delete_selected(struct Menu *menu, struct planet **planets_tab, int *num_planets, Vector2 mouse_pos, bool mouse_pressed, int SCREEN_WIDTH, int *followed_planet_index);

/** Handles user clicking the stop simulation button and returns true to signal the main loop to stop the simulation and return to the menu. 
 * When the stop simulation button is clicked, it checks if the button is pressed and returns true if it is, which can be used in the main loop to break out of the simulation and return to the menu.
 *
 * @param menu Pointer to the Menu structure containing the buttons and menu layout
 * @param mouse_pos The current position of the mouse cursor as a Vector2
 * @param mouse_pressed A boolean indicating whether the mouse button is currently pressed
 * @param SCREEN_WIDTH The width of the screen in pixels, used to determine the position of the stop simulation button within the menu panel
 * @param num_planets The number of planets in the simulation, used to determine the position of the stop simulation button within the menu panel
 * @return true if the stop simulation button is pressed, false otherwise
 */
bool menu_stop_sim(struct Menu *menu, Vector2 mouse_pos, bool mouse_pressed, int SCREEN_WIDTH, int num_planets);

/** Does all of the update menu functions in one call to reduce clutter in the main loop
 *
 * @param menu Pointer to the Menu structure containing the input fields, buttons, and menu layout
 * @param planets_tab Pointer to the array of planet structures representing the current planets in the simulation
 * @param num_planets Pointer to the integer storing the current number of planets in the simulation, used to update when adding or deleting planets
 * @param mouse_pos The current position of the mouse cursor as a Vector2
 * @param mouse_pressed A boolean indicating whether the mouse button is currently pressed
 * @param SCREEN_WIDTH The width of the screen in pixels, used to determine the position of menu elements within the menu panel
 * @param body_types An array of strings representing the different body types available in the simulation, used for type selection and computation in the menu
 * @param num_types The total number of available body types, used to cycle through types correctly in the menu
 * @param planet_file The file path to the input file where planet details are stored, used for adding new planet information when a body is added through the menu
 * @param followed_planet_index Pointer to an integer that stores the index of the currently followed planet, used to update it if necessary when deleting a planet through the menu
 * @param wheel The current value of the mouse wheel, used for scrolling through the menu list
 */
void update_menu(struct Menu *menu, struct planet **planets_tab, int *num_planets, Vector2 mouse_pos, bool mouse_pressed, int SCREEN_WIDTH, char **body_types, int num_types, const char *planet_file, int *followed_planet_index, float wheel);
#endif