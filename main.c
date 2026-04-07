#define _CRT_SECURE_NO_WARNINGS 
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Board dimension
#define DIM 5

// The various types of 'tiles' beside mine indicator (numbers)
#define TILE '#'
#define EMPTY '-'
#define MINE 'X'

// Functions
void print_player_board(void);
char dig_tile(int, int);
int check_win_condition(void);
void show_all_mines(void);
void dig_nearby_empties(int, int);
void initiate_board(int);
void place_mines(int);

// Global variables
int mine_count = 12;
// Board that the player sees where everything is hidden.
char player_board[DIM][DIM] = { {TILE, TILE, TILE, TILE, TILE}, 
								{TILE, TILE, TILE, TILE, TILE}, 
								{TILE, TILE, TILE, TILE, TILE},
								{TILE, TILE, TILE, TILE, TILE},
								{TILE, TILE, TILE, TILE, TILE} };

// Same board as above but "uncovered"
char visible_board[DIM][DIM] = { {MINE, MINE, '1', MINE, MINE}, 
								{MINE, '1', EMPTY, '1', MINE}, 
								{'1', EMPTY, EMPTY, EMPTY, '1'},
								{MINE, '1', EMPTY, '1', TILE},
								{MINE, MINE, '1', MINE, MINE} };

int main(void){
    int in_row, in_col;
    
    // Sets new seed for rand() so mine generation is always random.
    srand(time(NULL));
    initiate_board(5);
    
    for (int y = 0; y < DIM; y++){
        for (int x = 0; x < DIM; x++){
            printf("%c ", visible_board[y][x]);
        }
        printf("\n");
    }

    printf("\n ********** Minesweeper ********** \n"
        /*"1 - Easy \n"
        "2 - Medium \n"
        "3 - Hard \n\n"
        "Difficulty: \n\n"*/
        );
    
    // Game loop
    while (1){
        // Shows current board
        print_player_board();
        
        // Gets user input for what tiles to dig. repeats if input is invalid.
        printf("\n Pick digging coordinates ('row column') >");
        scanf("%d %d", &in_row, &in_col);
        while (in_row < 0 || in_row >= DIM || in_col < 0 || in_col >= DIM){
            printf("Invalid, example: '0 0' >");
            scanf("%d %d", &in_row, &in_col);
        }
        
        // What to do when revealing each type of tile.
        switch ( dig_tile(in_row, in_col) ){
			// Tiles with no surrounding mines. Revealing them opens all other adjacent empty tiles recursively.
			case EMPTY:
				dig_nearby_empties(in_row, in_col);
				break;
			
			// Tiles with a mine. Revealing causes losing condition.
			case MINE:
				show_all_mines();
				print_player_board();
				printf("\n BOOM!!! You tapped a mine, game over. \n");
				return 0;
		}
		
		// Checks if all tiles besides mines were dug, resulting in a win.
		if (check_win_condition() == 1){
			print_player_board();
			printf("\n All clear! Congrats, you win!"); 
			break;
		}
    }

    return 0;
}

// Displays the updated board after each an dig.
void print_player_board(void){
	int row = 0, col = 0;
	
	// This part shows the x-axis of the grid for reference.
	printf("\n  Column:");
	
	for (int col = 0; col < DIM; col++){
		printf(" %d ", col);
	}
	
	// This part shows the y-axis of the grid for reference
	printf("\n Rows: |");
	
	for (int col = 0; col < DIM; col++){
		printf("---"); // This seperates x-axis reference and the board.
	}
	
	// y-axis reference part continue
	for (row = 0; row < DIM; row++){
		col = 0;
		
		if (col == 0){
			printf("\n%7d| ", row);
		} // end
		
		// When the actual tiles the player sees are placed.
		for (col = 0; col < DIM; col++){
				printf(" %c ", player_board[row][col]);
		}
	}
	printf("\n");
}

// Replaces the hidden 'TILE's with the revealed one when dug.
char dig_tile(int row, int col){
	player_board[row][col] = visible_board[row][col];
	
	return visible_board[row][col];
}

// Checks if every non-mine tile was opened.
int check_win_condition(void){
	int row = 0, col = 0, 
	safe_tiles = (DIM * DIM) - mine_count, 
	checked_tiles = 0;

	for (row = 0; row < DIM; row++){
		for (col = 0; col < DIM; col++)
			if (player_board[row][col] != TILE && visible_board[row][col] != MINE)
				checked_tiles++;
	}
	
	if (checked_tiles == safe_tiles)
		return 1;
	else return 0;
}

// Reveals all mines on the board when one is revealed.
void show_all_mines(void){
	int row = 0, col = 0;

	for (row = 0; row < DIM; row++){
		for (col = 0; col < DIM; col++)
			if (visible_board[row][col] == MINE)
				dig_tile(row, col);
	}
}

void dig_nearby_empties(int row, int col){
    if (row < 0 || row >= DIM || col < 0 || col >= DIM)
        return;

    if (player_board[row][col] != TILE)
        return;

    if (visible_board[row][col] != EMPTY)
        return;

    player_board[row][col] = EMPTY;

    dig_nearby_empties(row + 1, col);
    dig_nearby_empties(row - 1, col);
    dig_nearby_empties(row, col + 1);
    dig_nearby_empties(row, col - 1);
}


void initiate_board(int mine_count){
	int row = 0, col = 0;
	
	// Reset both boards
	for (row = 0; row < DIM; row++){
		for (col = 0; col < DIM; col++){
			player_board[row][col] = TILE;
			visible_board[row][col] = EMPTY;
		}
	}
	place_mines(mine_count);
}

void place_mines(int mine_count){
    int placed_mines = 0;

    while (placed_mines < mine_count){
        int row = rand() % DIM;
        int col = rand() % DIM;

        if (visible_board[row][col] != MINE){
            visible_board[row][col] = MINE;
            placed_mines++;
        }
    }
}
