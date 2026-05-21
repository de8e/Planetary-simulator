#include "loader_planet.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct planet* load_planets_from_file(const char *filename, int *num_planets) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return NULL;
    }
    
    int count = 0;
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        if (line[0] != '\n' && line[0] != '#' && strncmp(line, "TYPES:", 6) != 0) count++;
    }
    
    printf("DEBUG: Total count = %d\n", count);
    *num_planets = count;
    struct planet *planets_tab = malloc(count * sizeof(struct planet));
    
    rewind(file); 
    
    int i = 0;
    while (fgets(line, sizeof(line), file) && i < count) {
        if (line[0] == '\n' || line[0] == '#' || strncmp(line, "TYPES:", 6) == 0) continue; // Skip empty lines, comments and type definitions
        
        char name[50], type[50];
        double mass, radius, pos_x, pos_y, vel_x, vel_y;
        
        sscanf(line, "%[^,],%[^,],%lf,%lf,%lf,%lf,%lf,%lf",
               name, type, &mass, &radius, &pos_x, &pos_y, &vel_x, &vel_y);
        
        strcpy(planets_tab[i].name, name);
        strcpy(planets_tab[i].type, type);
        planets_tab[i].mass = mass;
        planets_tab[i].radius = radius;
        planets_tab[i].position.x = pos_x;
        planets_tab[i].position.y = pos_y;
        planets_tab[i].velocity.x = vel_x;
        planets_tab[i].velocity.y = vel_y;
        planets_tab[i].acceleration.x = 0;
        planets_tab[i].acceleration.y = 0;
        planets_tab[i].is_hovered = false;
        planets_tab[i].trail_count = 0;
        planets_tab[i].trail_start = 0;
        for (int j = 0; j < TRAIL_LENGTH; j++) {
            planets_tab[i].trail[j].x = 0;
            planets_tab[i].trail[j].y = 0;
        }
        i++;
    }
    
    fclose(file);
    return planets_tab;
}

char **load_types_from_file(const char *filename, int *num_types) {
    FILE *file = fopen(filename, "r");
    if (!file) return NULL;

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "TYPES:", 6) == 0) {
            fclose(file);
            char *list = line + 6;
            list[strcspn(list, "\n")] = '\0';

            int count = 1;
            for (int i = 0; list[i]; i++) if (list[i] == ',') count++;

            char **types = malloc(count * sizeof(char *));
            *num_types = count;

            int i = 0;
            char *token = strtok(list, ",");
            while (token) {
                types[i++] = strdup(token);
                token = strtok(NULL, ",");
            }
            return types;
        }
    }
    fclose(file);
    return NULL;
}