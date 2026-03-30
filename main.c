#include <stdlib.h>
#include <stdio.h>
#include "utilities.h"
#include "game.h"
#include "types.h"

square_t** create_grid(int, int);
void free_grid(square_t**, int);

int main() {
	int x, y, option, game_over;
	int size_x, size_y, diff, mines, cleared, target;
	square_t** grid;

	get_params(&size_x, &size_y, &diff);
	
	grid = create_grid(size_x, size_y);

	if(!grid) {
		printf("There was an error initializing the grid.");
		return -1;
	}

	mines = get_mines(size_x, size_y, diff);
	game_over = 0;
	cleared = 0;
	target = size_x * size_y - mines;

	initialize_grid(grid, size_x, size_y, mines);
	cls();
	print_grid(grid, size_x, size_y, mines);

	while(!game_over) {
		get_choices(size_x, size_y, &x, &y, &option);
		cls();
		game_over = update_game(grid, size_x, size_y, x, y, option, target, &mines, &cleared);
		print_grid(grid, size_x, size_y, mines);
	}
	print_end_message(size_x, size_y, game_over, diff);

	free_grid(grid, size_y);
	return 0;
}

square_t** create_grid(int size_x, int size_y) {

	square_t** grid;
	int i, j;

	grid = malloc(size_y * sizeof(square_t*));
	if (!grid) {
		return NULL;
	}

	for(i = 0; i < size_y; i++) {
		grid[i] = malloc(size_x * sizeof(square_t));
		if(!(grid[i])) {
			for(j = 0; j < i; j++) {
				free(grid[j]);
			}
			free(grid);
			return NULL;
		}
	}

	return grid;
}

void free_grid(square_t** grid, int size_y) {
	int i;

	for(i = 0; i < size_y; i++) {
		free(grid[i]);
	}
	free(grid);
}

/*
Mat[5][2] = (*(Mat + 5))[2] = *(*(Mat + 5) + 2)

Se contiguo: Mat[5][2] = *(Mat + 5*dim(Mat[0]) + 2)

Mat[5] = *(Mat + 5)
*/