#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "game.h"
#include "types.h"

void print_grid(square_t** grid, int size_x, int size_y, int mines) {
	int i, j;

	printf("\t ");
	for(i = 0; i < size_x; i++) {
		printf("%d", i+1);
		if(i >= 9) {
			printf("  ");
		}
		else{
			printf("   ");
		}
	}
	printf("\n");

	for(i = 0; i < size_y; i++) {
		printf("%d\t", i+1);
		for(j = 0; j < size_x; j++) {

			if(grid[i][j].showing) {
				if(grid[i][j].flag) {
					printf("[f]");
				}
				else if (grid[i][j].bombs != -1) {
					printf("[%d]", grid[i][j].bombs);
				}
				else {
					printf("[B]");
				}
			}
			else {
				printf("[ ]");
			}
			printf(" ");
		}
		printf("\n");
	}

	printf("\nMines left: %d\n", mines);

}

void initialize_grid(square_t** grid, int size_x, int size_y, int mines) {
	int i, j;
	int x, y;
	srand(time(NULL));

	for(i = 0; i < size_y; i++) {
		for(j = 0; j < size_x; j++) {
			grid[i][j].bombs = 0;
			grid[i][j].showing = 0;
			grid[i][j].flag = 0;
		}
	}

	while (mines) {
		x = rand() % size_x;
		y = rand() % size_y;
		if (!grid[y][x].bombs) {
			grid[y][x].bombs = -1;
			mines--;
		}
	}

	for(i = 0; i < size_y; i++) {
		for(j = 0; j < size_x; j++) {

			if (grid[i][j].bombs == -1) {
				continue;
			}
			
			if (i != 0) {
				if (grid[i-1][j].bombs == -1) {
					(grid[i][j].bombs)++;
				}
				if (j != 0) {
					if (grid[i-1][j-1].bombs == -1) {
						(grid[i][j].bombs)++;
					}
				}
				if (j + 1 != size_x) {
					if (grid[i-1][j+1].bombs == -1) {
						(grid[i][j].bombs)++;
					}
				}
			}

			if (i + 1 != size_y) {
				if (grid[i+1][j].bombs == -1) {
					(grid[i][j].bombs)++;
				}
				if (j != 0) {
					if (grid[i+1][j-1].bombs == -1) {
						(grid[i][j].bombs)++;
					}
				}
				if (j + 1 != size_x) {
					if (grid[i+1][j+1].bombs == -1) {
						(grid[i][j].bombs)++;
					}
				}
			}

			if (j != 0) {
				if (grid[i][j-1].bombs == -1) {
					(grid[i][j].bombs)++;
				}
			}
			if (j + 1 != size_x) {
				if (grid[i][j+1].bombs == -1) {
					(grid[i][j].bombs)++;
				}
			}
		}
	}
}

void get_params(int* size_x, int* size_y, int* difficulty) {
	
	int num;

	do {
		printf("Choose the width of the grid: ");
		scanf("%d", &num);
	} while(num < 1);
	*size_x = num;

	do {
		printf("Choose the height of the grid: ");
		scanf("%d", &num);
	} while(num < 1);
	*size_y = num;

	do {
		printf("Choose a difficulty (from 1 to 3): ");
		scanf("%d", &num);
	} while(num > 3 || num < 1);
	*difficulty = num;
	getchar();
}

int get_mines(int size_x, int size_y, int difficulty) {
	return (size_x * size_y) / 4 - ((3 - difficulty) * size_x * size_y / 16);
}

void get_choices(int size_x, int size_y, int* x, int* y, int* option) {
	char buffer[32];
	int i;
	
	do {
		printf("Please provide a move (format: f2x4 where the first letter is 'c' or 'f' c to check f to flag\nthe first number is the x position, the second one is the y position): ");
		fgets(buffer, sizeof(buffer), stdin);

		for(i = 0; (buffer[i] > '9' || buffer[i] < '0') && buffer[i] != '\0'; i++);
		
		if(buffer[i] == '\0') {
			printf("Please a valid number.\n");
			continue;
		}
		else {
			*x = atoi(buffer + i);
		}

		for(i; buffer[i] != 'x' && buffer[i] != '\0'; i++);

		if(buffer[i] == '\0') {
			printf("Please enter the 'x'.\n");
			continue;
		}

		for(i; (buffer[i] > '9' || buffer[i] < '0') && buffer[i] != '\0'; i++);
		
		if(buffer[i] == '\0') {
			printf("Please a valid number.\n");
			continue;
		}
		else {
			*y = atoi(buffer + i);
		}

		if (strchr(buffer, '\n') == NULL )
      while (getchar() != '\n')
        continue;

	} while((buffer[0] != 'f' && buffer[0] != 'c') || *x == 0 || *y == 0 || *x > size_x || *y > size_y);

	if(buffer[0] == 'f') {
		*option = 1;
	}
	else {
		*option = 2;
	}
	(*x)--;
	(*y)--;
}

int update_game(square_t** grid, int size_x, int size_y, int x, int y, int choice, int target, int* mines, int* chosen) {


	if (choice == 2){

		if (grid[y][x].showing && !grid[y][x].flag) {
			printf("You already picked that one.\n");
			return 0;
		}

		if (grid[y][x].bombs == -1) {
			grid[y][x].flag = 0;
			grid[y][x].showing = 1;
			return -1;
		}
		else if (grid[y][x].bombs == 0) {
			grid[y][x].flag = 0;
			flood_fill(grid, size_x, size_y, x, y, chosen);
		}
		else {
			grid[y][x].flag = 0;
			grid[y][x].showing = 1;
			(*chosen)++;
		}

	}
	else {

		if (grid[y][x].showing && !grid[y][x].flag) {
			printf("You already picked that one.\n");
			return 0;
		}

		grid[y][x].flag = !(grid[y][x].flag);
		grid[y][x].showing = !(grid[y][x].showing);

		if(grid[y][x].flag) {
			(*mines)--;
		}
		else{
			(*mines)++;
		}
	}

	if (target == *chosen) {
		return 1;
	}


	return 0;
}

void flood_fill(square_t** grid, int size_x, int size_y, int x, int y, int* chosen) {
	
	int i, j;

	if (x < 0 || x >= size_x ||
			y < 0 || y >= size_y ||
			grid[y][x].showing == 1) {
		return;
	}
	
	(*chosen)++;
	grid[y][x].showing = 1;

	if (grid[y][x].bombs != 0) {
		return;
	}

	for(i = -1; i <= 1; i++) {
		for(j = -1; j <= 1; j++) {
			if(!(j == 0 && i == 0)) {
				flood_fill(grid, size_x, size_y, x + j, y + i, chosen);
			}
		}
	}
}

void print_end_message(int size_x, int size_y, int result, int difficulty) {

	if(result == 1) {
		printf("Congratulations you beat %dx%d on difficulty %d.\n", size_x, size_y, difficulty);
	}
	else {
		printf("Sadly you have been conquered by %dx%d on difficulty %d.\n", size_x, size_y, difficulty);
	}

}