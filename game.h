#ifndef GAME_H
#define GAME_H

#include "types.h"

void print_grid(square_t**, int, int, int);
void initialize_grid(square_t**, int, int, int);
void get_params(int*, int*, int*);
void get_choices(int, int, int*, int*, int*);
void print_end_message(int, int, int, int);
void flood_fill(square_t**, int, int, int, int, int*);
int get_mines(int, int, int);
int update_game(square_t**, int, int, int, int, int, int, int*, int*);

#endif