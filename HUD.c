#include "HUD.h" 
#include "raylib.h"
#include <stdio.h>
#include <string.h>
#include "general_functions.h"
#include "motion_trajectory_functions.h"
#include "graphic_functions.h"




// Updates the button's hover state by checking if the mouse cursor is within its rectangle.
void update_button( struct Button* button, struct Vector2 mouse_pos) {
    button->is_hovered = CheckCollisionPointRec(mouse_pos, button->rect);
}


// Returns true if the button is currently hovered and the mouse left button was pressed.
bool is_button_pressed(struct Button button, struct Vector2 mouse_pos, bool mouse_pressed) {
    return (button.is_hovered && mouse_pressed);
}

//Controls the simulation speed based on user input mouse or button clicks 
void sim_speed_control(int *sim_speed, int *last_speed, struct Vector2 mouse_pos, bool mouse_pressed, int active_field, struct Button play, struct Button pause, struct Button speed_1x, struct Button speed_2x, struct Button speed_4x, struct Button speed_10x) {
    
    update_button(&play, mouse_pos);
    update_button(&pause, mouse_pos);
    update_button(&speed_1x, mouse_pos);
    update_button(&speed_2x, mouse_pos);
    update_button(&speed_4x, mouse_pos);
    update_button(&speed_10x, mouse_pos);
    
    bool space_pressed = IsKeyPressed(KEY_SPACE) && active_field == 0;
    if (space_pressed || is_button_pressed(play, mouse_pos, mouse_pressed) || is_button_pressed(pause, mouse_pos, mouse_pressed)) {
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
void zoom_control(Camera2D *camera, Vector2 mouseCurrentPos, float wheel, bool mouse_over_menu) {
    if (wheel != 0 && !mouse_over_menu) {
        Vector2 mouseWorldPosBefore = GetScreenToWorld2D(mouseCurrentPos, *camera);
        camera->zoom += wheel * 0.1f;
        if (camera->zoom < 0.1f) camera->zoom = 0.1f;
        if (camera->zoom > 10.0f) camera->zoom = 10.0f;
        Vector2 mouseWorldPosAfter = GetScreenToWorld2D(mouseCurrentPos, *camera);
        camera->target.x += (mouseWorldPosBefore.x - mouseWorldPosAfter.x);
        camera->target.y += (mouseWorldPosBefore.y - mouseWorldPosAfter.y);
    }
}


void draw_text_during_simulation(float t, int sim_speed, struct Button play, struct Button pause, struct Button speed_1x, struct Button speed_2x, struct Button speed_4x, struct Button speed_10x) {
    DrawText(TextFormat("Time: %.2f years", t / (365.25f * 86400.0f)), 10, 10, 20, WHITE);
    DrawText(TextFormat("FPS: %d", GetFPS()), 10, 35, 20, WHITE);
    if (sim_speed == 0) {
        DrawText("PAUSED", 10, 60, 20, RED);

        DrawRectangleRec(play.rect, play.is_hovered ? DARKGRAY : GRAY);
        DrawRectangleLinesEx(play.rect, 2, (sim_speed == 0) ? RED : WHITE);
        DrawText(play.text, play.rect.x + 20, play.rect.y + 8, 20, WHITE);
    }
    else {
        DrawText(TextFormat("Current Speed: %dx", sim_speed), 10, 60, 20, GREEN);
        DrawRectangleRec(pause.rect, pause.is_hovered ? DARKGRAY : GRAY);
        DrawRectangleLinesEx(pause.rect, 2, (sim_speed == 0) ? GREEN : WHITE);
        DrawText(pause.text, pause.rect.x + 20, pause.rect.y + 8, 20, WHITE);
    }

    DrawRectangleRec(speed_1x.rect, speed_1x.is_hovered ? DARKGRAY : GRAY);
    DrawRectangleLinesEx(speed_1x.rect, 2, (sim_speed == 1) ? GREEN : WHITE);
    DrawText(speed_1x.text, speed_1x.rect.x + 20, speed_1x.rect.y + 8, 20, WHITE);
    
    DrawRectangleRec(speed_2x.rect, speed_2x.is_hovered ? DARKGRAY : GRAY);
    DrawRectangleLinesEx(speed_2x.rect, 2, (sim_speed == 2) ? GREEN : WHITE);
    DrawText(speed_2x.text, speed_2x.rect.x + 20, speed_2x.rect.y + 8, 20, WHITE);
    
    DrawRectangleRec(speed_4x.rect, speed_4x.is_hovered ? DARKGRAY : GRAY);
    DrawRectangleLinesEx(speed_4x.rect, 2, (sim_speed == 4) ? GREEN : WHITE);
    DrawText(speed_4x.text, speed_4x.rect.x + 20, speed_4x.rect.y + 8, 20, WHITE);
    
    DrawRectangleRec(speed_10x.rect, speed_10x.is_hovered ? DARKGRAY : GRAY);
    DrawRectangleLinesEx(speed_10x.rect, 2, (sim_speed == 10) ? GREEN : WHITE);
    DrawText(speed_10x.text, speed_10x.rect.x + 13, speed_10x.rect.y + 8, 20, WHITE);
}

// checks if cursor is on planet and updates the hover state of the planet accordingly
void update_planet_hover_state(struct planet *planet, Vector2 mouse_pos, int SCREEN_WIDTH, int SCREEN_HEIGHT, Camera2D camera) {
    Vector2 world_pos = {
        planet->position.x / POSITION_SCALE,
        planet->position.y / POSITION_SCALE
    };
    Vector2 screen_pos = GetWorldToScreen2D(world_pos, camera);
    float draw_radius = planet->radius / RADIUS_SCALE;
    if (draw_radius < 10.0f) draw_radius = 10.0f;
    planet->is_hovered = CheckCollisionPointCircle(mouse_pos, screen_pos, draw_radius);
}

// Returns true if the planet is currently hovered and the mouse left button was pressed.
bool is_planet_pressed(struct planet *planet, struct Vector2 mouse_pos, bool mouse_pressed) {
    return (planet->is_hovered && mouse_pressed);
}

// If the mouse is pressed and hovering a planet, set that planet as the followed planet.
void follow_planet_with_camera(Camera2D *camera, struct planet *planets_tab, int num_planets, bool mouse_pressed, int SCREEN_WIDTH, int SCREEN_HEIGHT, int *followed_planet_index) {
    Vector2 mouse_pos = GetMousePosition();
    
    for (int i = 0; i < num_planets; i++) {
        update_planet_hover_state(&planets_tab[i], mouse_pos, SCREEN_WIDTH, SCREEN_HEIGHT, *camera);
    }
    
    if (mouse_pressed) {
        bool planet_clicked = false;
        for (int i = 0; i < num_planets; i++) {
            if (planets_tab[i].is_hovered) {
                *followed_planet_index = i;
                planet_clicked = true;
                printf("Now following planet: %s\n", planets_tab[i].name);
                break;
            }
        }
        if (!planet_clicked && *followed_planet_index != -1 && *followed_planet_index < num_planets) {
            if (mouse_pos.x < SCREEN_WIDTH - 190) {
                *followed_planet_index = -1;
                printf("Stopped following planet\n");
            }
        }
    }

    if (*followed_planet_index != -1 && *followed_planet_index < num_planets) {
        Vector2 pos = planets_tab[*followed_planet_index].position;
        camera->target.x = pos.x / POSITION_SCALE;
        camera->target.y = pos.y / POSITION_SCALE;
    }
}

// Checks if any planet is hovered by the mouse cursor
bool is_any_planet_hovered(struct planet *planets_tab, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        if (planets_tab[i].is_hovered) {
            return true;
        }
    }
    return false;
}

//when left ,ouse button is held down
//the camera pans by the delta of the mouse movement before and after divided by zoom to hav ethe same panning speed
void pan(struct planet *planets_tab, int num_planets, Camera2D *camera, Vector2 mouseCurrentPos, Vector2 *mousePrevPos, bool isClicking, bool mouse_over_menu) {
    // Only pan if left mouse is held down AND no planet is currently hovered
    if (isClicking && !is_any_planet_hovered(planets_tab, num_planets) && !mouse_over_menu) {
        Vector2 delta = { 
            mouseCurrentPos.x - (*mousePrevPos).x, 
            mouseCurrentPos.y - (*mousePrevPos).y 
        };
        camera->target.x -= delta.x / camera->zoom;
            camera->target.y -= delta.y / camera->zoom;
        }
    *mousePrevPos = mouseCurrentPos;
}

//
void pan_zoom_control(struct planet *planets_tab, int num_planets, Camera2D *camera, Vector2 mouseCurrentPos, Vector2 *mousePrevPos, float wheel, bool isClicking, bool mouse_over_menu) {
    zoom_control(camera, mouseCurrentPos, wheel, mouse_over_menu);
    pan(planets_tab, num_planets, camera, mouseCurrentPos, mousePrevPos, isClicking, mouse_over_menu);
}

//scolls the planet list in the menu if the mouse is over it and the wheel is moved
void update_menu_list_scroll(struct Menu *menu, Vector2 mouse_pos, float wheel, int SCREEN_WIDTH, int num_planets) {
    if (wheel == 0) return;
    int panel_x = SCREEN_WIDTH - 190;
    Rectangle list_area = { panel_x, menu->panel.y, 180, MENU_LIST_HEIGHT };
    if (CheckCollisionPointRec(mouse_pos, list_area)) {
        menu->list_scroll -= (int)wheel;
        int max_scroll = num_planets - MENU_LIST_VISIBLE;
        if (max_scroll < 0) max_scroll = 0;
        if (menu->list_scroll < 0) menu->list_scroll = 0;
        if (menu->list_scroll > max_scroll) menu->list_scroll = max_scroll;
    }
}

// Checks if the mouse cursor is currently over the menu panel area to prevent interactions with the simulation when using the menu.
bool is_mouse_over_menu(const struct Menu *menu, Vector2 mouse_pos, int SCREEN_WIDTH) {
    int panel_x = SCREEN_WIDTH - 190;
    int panel_height = MENU_LIST_HEIGHT + 465;
    Rectangle menu_area = { panel_x, menu->panel.y, menu->panel.width, panel_height };
    return CheckCollisionPointRec(mouse_pos, menu_area);
}

// Draws the menu panel
void draw_menu_panel(struct Menu menu, int SCREEN_WIDTH, char **body_types, int num_types, struct planet *planets_tab, int num_planets, int followed_planet_index) {
    int panel_x = SCREEN_WIDTH - 190;
    int panel_height = MENU_LIST_HEIGHT + 465;

    DrawRectangle(panel_x, menu.panel.y, menu.panel.width, panel_height, Fade(DARKGRAY, 0.85f));
    DrawRectangleLinesEx((Rectangle){panel_x, menu.panel.y, menu.panel.width, panel_height}, 2, LIGHTGRAY);

    // Scrollable planet list
    int visible = num_planets - menu.list_scroll;
    if (visible > MENU_LIST_VISIBLE) visible = MENU_LIST_VISIBLE;
    DrawText(TextFormat("Bodies (%d):", num_planets), panel_x + 10, menu.panel.y + 10, 14, LIGHTGRAY);
    for (int i = 0; i < visible; i++) {
        int pi = menu.list_scroll + i;
        Color c;
        if (pi == followed_planet_index) {
            c = ORANGE;
        } else if (planets_tab[pi].is_hovered) {
            c = YELLOW;
        } else {
            c = WHITE;
        }
        DrawText(planets_tab[pi].name, panel_x + 10, menu.panel.y + 28 + i * 16, 13, c);
    }
    if (num_planets > MENU_LIST_VISIBLE) {
        DrawText(TextFormat("%d-%d / %d", menu.list_scroll + 1,
                            menu.list_scroll + visible, num_planets),
                 panel_x + 90, menu.panel.y + 10, 11, GRAY);
    }

    // Separator
    int sep_y = menu.panel.y + MENU_LIST_HEIGHT + 5;
    DrawLine(panel_x + 5, sep_y, panel_x + menu.panel.width - 5, sep_y, LIGHTGRAY);

    // Add Body form below separator
    int form_y = sep_y + 8;
    DrawText("Add Body", panel_x + 10, form_y, 14, GREEN);
    DrawText("Name:", panel_x + 10, form_y + 20, 14, LIGHTGRAY);
    DrawRectangle(panel_x + 10, form_y + 36, 160, 22, BLACK);
    if (menu.active_field == 1) {
        DrawRectangleLines(panel_x + 10, form_y + 36, 160, 22, WHITE);
    } else {
        DrawRectangleLines(panel_x + 10, form_y + 36, 160, 22, LIGHTGRAY);
    }
    DrawText(menu.name_input, panel_x + 14, form_y + 40, 14, WHITE);
    DrawText("Type:", panel_x + 10, form_y + 64, 14, LIGHTGRAY);
    DrawText(body_types[menu.type_index], panel_x + 10, form_y + 82, 14, WHITE);
    if (menu.input_is_mass) {
        DrawText("Mass(kg):[click to switch]", panel_x + 10, form_y + 105, 11, LIGHTGRAY);
    } else {
        DrawText("Radius(m):[click to switch]", panel_x + 10, form_y + 105, 11, LIGHTGRAY);
    }
    DrawRectangle(panel_x + 10, form_y + 120, 160, 22, BLACK);
    if (menu.active_field == 2) {
        DrawRectangleLines(panel_x + 10, form_y + 120, 160, 22, WHITE);
    } else {
        DrawRectangleLines(panel_x + 10, form_y + 120, 160, 22, LIGHTGRAY);
    }
    DrawText(menu.value_input, panel_x + 14, form_y + 124, 14, WHITE);
    DrawText(menu.computed_display, panel_x + 10, form_y + 148, 12, YELLOW);

    DrawText("Pos X (m):", panel_x + 10, form_y + 164, 14, LIGHTGRAY);
    DrawRectangle(panel_x + 10, form_y + 180, 160, 22, BLACK);
    if (menu.active_field == 3) {
        DrawRectangleLines(panel_x + 10, form_y + 180, 160, 22, WHITE);
    } else {
        DrawRectangleLines(panel_x + 10, form_y + 180, 160, 22, LIGHTGRAY);
    }
    DrawText(menu.pos_x_input, panel_x + 14, form_y + 184, 14, WHITE);

    DrawText("Pos Y (m):", panel_x + 10, form_y + 208, 14, LIGHTGRAY);
    DrawRectangle(panel_x + 10, form_y + 224, 160, 22, BLACK);
    if (menu.active_field == 4) {
        DrawRectangleLines(panel_x + 10, form_y + 224, 160, 22, WHITE);
    } else {
        DrawRectangleLines(panel_x + 10, form_y + 224, 160, 22, LIGHTGRAY);
    }
    DrawText(menu.pos_y_input, panel_x + 14, form_y + 228, 14, WHITE);

    DrawText("Vel X (m/s):", panel_x + 10, form_y + 252, 14, LIGHTGRAY);
    DrawRectangle(panel_x + 10, form_y + 268, 160, 22, BLACK);
    if (menu.active_field == 5) {
        DrawRectangleLines(panel_x + 10, form_y + 268, 160, 22, WHITE);
    } else {
        DrawRectangleLines(panel_x + 10, form_y + 268, 160, 22, LIGHTGRAY);
    }
    DrawText(menu.vel_x_input, panel_x + 14, form_y + 272, 14, WHITE);

    DrawText("Vel Y (m/s):", panel_x + 10, form_y + 296, 14, LIGHTGRAY);
    DrawRectangle(panel_x + 10, form_y + 312, 160, 22, BLACK);
    if (menu.active_field == 6) {
        DrawRectangleLines(panel_x + 10, form_y + 312, 160, 22, WHITE);
    } else {
        DrawRectangleLines(panel_x + 10, form_y + 312, 160, 22, LIGHTGRAY);
    }
    DrawText(menu.vel_y_input, panel_x + 14, form_y + 316, 14, WHITE);
}

//handles user typing input
void update_menu_typing(struct Menu *menu) {
    if (menu->active_field == 0) return;

    char *buffer;
    if (menu->active_field == 1) {
        buffer = menu->name_input;
    } else if (menu->active_field == 2) {
        buffer = menu->value_input;
    } else if (menu->active_field == 3) {
        buffer = menu->pos_x_input;
    } else if (menu->active_field == 4) {
        buffer = menu->pos_y_input;
    } else if (menu->active_field == 5) {
        buffer = menu->vel_x_input;
    } else if (menu->active_field == 6) {
        buffer = menu->vel_y_input;
    } else {
        return;
    }
    int max_len = 19;
    int len     = strlen(buffer);

    int ch = GetCharPressed();
    while (ch > 0) {
        if (len < max_len) {
            buffer[len]     = (char)ch;
            buffer[len + 1] = '\0';
            len++;
        }
        ch = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && len > 0) {
        buffer[len - 1] = '\0';
    }
}

//handles user clicking on the type field to change the type of the planet being added
void update_menu_type(struct Menu *menu, Vector2 mouse_pos, bool mouse_pressed, int SCREEN_WIDTH, int num_types, int num_planets) {
    if (!mouse_pressed) return;

    int panel_x    = SCREEN_WIDTH - 190;
    int form_y     = menu->panel.y + MENU_LIST_HEIGHT + 13;
    Rectangle type_box = { panel_x + 10, form_y + 82, 160, 25 };

    if (CheckCollisionPointRec(mouse_pos, type_box)) {
        menu->type_index = menu->type_index + 1;
        if (menu->type_index >= num_types) {
            menu->type_index = 0;
        }
    }
}

//handles user clicking on the mass/radius label to switch between inputting mass or radius and updates the computed display accordingly
void update_menu_compute(struct Menu *menu, Vector2 mouse_pos, bool mouse_pressed, int SCREEN_WIDTH, char **body_types, int num_planets) {
    int panel_x = SCREEN_WIDTH - 190;
    int form_y  = menu->panel.y + MENU_LIST_HEIGHT + 13;
    Rectangle label_box = { panel_x + 10, form_y + 105, 160, 20 };

    if (mouse_pressed && CheckCollisionPointRec(mouse_pos, label_box)) {
        menu->input_is_mass = !menu->input_is_mass;
        menu->value_input[0] = '\0';
        menu->computed_display[0] = '\0';
    }

    if (strlen(menu->value_input) > 0) {
        struct planet temp = { 0 };
        strcpy(temp.type, body_types[menu->type_index]);
        float val = atof(menu->value_input);

        if (menu->input_is_mass) {
            temp.mass = val;
            float r = radius_planet(temp);
            snprintf(menu->computed_display, 40, "Radius: %.2e m", r);
        } else {
            temp.radius = val;
            float m = mass_planet(temp);
            snprintf(menu->computed_display, 40, "Mass: %.2e kg", m);
        }
    } else {
        menu->computed_display[0] = '\0';
    }
}

//handles user clicking the add body button and adds the body to the simulation if all required fields are filled out, also appends the new body to the input file
void menu_add_body(struct Menu *menu, struct planet **planets_tab, int *num_planets,
                   Vector2 mouse_pos, bool mouse_pressed, int SCREEN_WIDTH, char **body_types,
                   const char *planet_file) {
    int panel_x   = SCREEN_WIDTH - 190;
    int form_y    = menu->panel.y + MENU_LIST_HEIGHT + 13;
    int btn_y     = form_y + 340;

    menu->add_body.rect = (Rectangle){ panel_x + 10, btn_y, 160, 28 };
    update_button(&menu->add_body, mouse_pos);

    if (menu->add_body.is_hovered) {
        DrawRectangleRec(menu->add_body.rect, DARKGREEN);
    } else {
        DrawRectangleRec(menu->add_body.rect, GREEN);
    }
    DrawRectangleLinesEx(menu->add_body.rect, 2, WHITE);
    DrawText("Add Body", panel_x + 45, btn_y + 6, 14, BLACK);

    if (!is_button_pressed(menu->add_body, mouse_pos, mouse_pressed)) return;
    if (strlen(menu->name_input) == 0 || strlen(menu->value_input) == 0) return;
    if (strlen(menu->pos_x_input) == 0 || strlen(menu->pos_y_input) == 0) return;
    if (strlen(menu->vel_x_input) == 0 || strlen(menu->vel_y_input) == 0) return;

    *planets_tab = realloc(*planets_tab, (*num_planets + 1) * sizeof(struct planet));
    struct planet *p = &(*planets_tab)[*num_planets];
    memset(p, 0, sizeof(struct planet));

    strcpy(p->name, menu->name_input);
    strcpy(p->type, body_types[menu->type_index]);
    float val = atof(menu->value_input);
    if (menu->input_is_mass) {
        p->mass   = val;
        p->radius = radius_planet(*p);
    } else {
        p->radius = val;
        p->mass   = mass_planet(*p);
    }
    p->position.x = atof(menu->pos_x_input);
    p->position.y = atof(menu->pos_y_input);
    p->velocity.x = atof(menu->vel_x_input);
    p->velocity.y = atof(menu->vel_y_input);
    (*num_planets)++;

    FILE *f = fopen(planet_file, "a");
    if (f) {
        fprintf(f, "\n%s,%s,%.6e,%.6e,%.6e,%.6e,%.6e,%.6e\n",
                p->name, p->type, p->mass, p->radius,
                p->position.x, p->position.y,
                p->velocity.x, p->velocity.y);
        fclose(f);
    }

    menu->name_input[0]       = '\0';
    menu->value_input[0]      = '\0';
    menu->computed_display[0] = '\0';
    menu->pos_x_input[0]      = '\0';
    menu->pos_y_input[0]      = '\0';
    menu->vel_x_input[0]      = '\0';
    menu->vel_y_input[0]      = '\0';
    menu->active_field        = 0;
}

//handles user clicking the delete body button and deletes the selected body from the simulation, also updates the input file by rewriting it without the deleted body
void menu_delete_selected(struct Menu *menu, struct planet **planets_tab, int *num_planets,
                          Vector2 mouse_pos, bool mouse_pressed, int SCREEN_WIDTH, int *followed_planet_index) {
    int panel_x = SCREEN_WIDTH - 190;
    int form_y  = menu->panel.y + MENU_LIST_HEIGHT + 13;
    int btn_y   = form_y + 372;

    menu->delete_selected.rect = (Rectangle){ panel_x + 10, btn_y, 160, 28 };
    update_button(&menu->delete_selected, mouse_pos);

    int hovered_index = *followed_planet_index;

    if (hovered_index >= 0) {
        if (menu->delete_selected.is_hovered) {
            DrawRectangleRec(menu->delete_selected.rect, MAROON);
        } else {
            DrawRectangleRec(menu->delete_selected.rect, RED);
        }
        DrawRectangleLinesEx(menu->delete_selected.rect, 2, WHITE);
        DrawText("Delete Selected", panel_x + 15, btn_y + 6, 14, WHITE);
    } else {
        DrawRectangleRec(menu->delete_selected.rect, DARKGRAY);
        DrawRectangleLinesEx(menu->delete_selected.rect, 2, GRAY);
        DrawText("Delete Selected", panel_x + 15, btn_y + 6, 14, GRAY);
        return;
    }

    if (!is_button_pressed(menu->delete_selected, mouse_pos, mouse_pressed)) return;

    for (int i = hovered_index; i < *num_planets - 1; i++) {
        (*planets_tab)[i] = (*planets_tab)[i + 1];
    }
    (*num_planets)--;
    if (*num_planets > 0) {
        *planets_tab = realloc(*planets_tab, (*num_planets) * sizeof(struct planet));
    }
    if (*followed_planet_index == hovered_index) {
        *followed_planet_index = -1;
    } else if (*followed_planet_index > hovered_index) {
        (*followed_planet_index)--;
    }
}

//handles user clicking the stop simulation button and returns true to signal the main loop to stop the simulation and return to the menu
bool menu_stop_sim(struct Menu *menu, Vector2 mouse_pos, bool mouse_pressed, int SCREEN_WIDTH, int num_planets) {
    int panel_x = SCREEN_WIDTH - 190;
    int form_y  = menu->panel.y + MENU_LIST_HEIGHT + 13;
    int btn_y   = form_y + 408;

    menu->stop_sim.rect = (Rectangle){ panel_x + 10, btn_y, 160, 28 };
    update_button(&menu->stop_sim, mouse_pos);

    if (menu->stop_sim.is_hovered) {
        DrawRectangleRec(menu->stop_sim.rect, DARKGRAY);
    } else {
        DrawRectangleRec(menu->stop_sim.rect, GRAY);
    }
    DrawRectangleLinesEx(menu->stop_sim.rect, 2, WHITE);
    DrawText("Stop Simulation", panel_x + 18, btn_y + 6, 14, WHITE);

    return is_button_pressed(menu->stop_sim, mouse_pos, mouse_pressed);
}

//handles user clicking on the input fields to set the active field for typing input
void update_menu_focus(struct Menu *menu, Vector2 mouse_pos, bool mouse_pressed, int SCREEN_WIDTH, int num_planets) {
    if (!mouse_pressed) return;

    int panel_x  = SCREEN_WIDTH - 190;
    int form_y   = menu->panel.y + MENU_LIST_HEIGHT + 13;
    Rectangle name_box  = { panel_x + 10, form_y + 36,  160, 22 };
    Rectangle value_box = { panel_x + 10, form_y + 120, 160, 22 };
    Rectangle pos_x_box = { panel_x + 10, form_y + 180, 160, 22 };
    Rectangle pos_y_box = { panel_x + 10, form_y + 224, 160, 22 };
    Rectangle vel_x_box = { panel_x + 10, form_y + 268, 160, 22 };
    Rectangle vel_y_box = { panel_x + 10, form_y + 312, 160, 22 };

    if (CheckCollisionPointRec(mouse_pos, name_box)) {
        menu->active_field = 1;
    } else if (CheckCollisionPointRec(mouse_pos, value_box)) {
        menu->active_field = 2;
    } else if (CheckCollisionPointRec(mouse_pos, pos_x_box)) {
        menu->active_field = 3;
    } else if (CheckCollisionPointRec(mouse_pos, pos_y_box)) {
        menu->active_field = 4;
    } else if (CheckCollisionPointRec(mouse_pos, vel_x_box)) {
        menu->active_field = 5;
    } else if (CheckCollisionPointRec(mouse_pos, vel_y_box)) {
        menu->active_field = 6;
    } else {
        menu->active_field = 0;
    }
}

void update_menu(struct Menu *menu, struct planet **planets_tab, int *num_planets, Vector2 mouse_pos, bool mouse_pressed, int SCREEN_WIDTH, char **body_types, int num_types, const char *planet_file, int *followed_planet_index, float wheel) {
    update_menu_focus(menu, mouse_pos, mouse_pressed, SCREEN_WIDTH, *num_planets);
    update_menu_typing(menu);
    update_menu_type(menu, mouse_pos, mouse_pressed, SCREEN_WIDTH, num_types, *num_planets);
    update_menu_compute(menu, mouse_pos, mouse_pressed, SCREEN_WIDTH, body_types, *num_planets);
    menu_add_body(menu, planets_tab, num_planets, mouse_pos, mouse_pressed, SCREEN_WIDTH, body_types, planet_file);
    menu_delete_selected(menu, planets_tab, num_planets, mouse_pos, mouse_pressed, SCREEN_WIDTH, followed_planet_index);
    update_menu_list_scroll(menu, mouse_pos, wheel, SCREEN_WIDTH, *num_planets);
}

