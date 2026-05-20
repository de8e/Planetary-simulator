#ifndef planet_loader_H
#define planet_loader_H
#include "raylib.h"
#include <stdio.h>      
#include "general_functions.h"

struct planet* load_planets_from_file(const char *filename, int *num_planets);
char **load_types_from_file(const char *filename, int *num_types);

#endif