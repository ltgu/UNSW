// COMP1511 Prepare Checkerboard
// Prints a checkerboard using a 2D array.

// Written 18-03-2022
// By L.T.GU (z5419487)

#include <stdio.h>
#include <assert.h>

#define BOARD_LENGTH 8
#define PIECE_RED 'R'
#define PIECE_BLACK 'B'
#define PIECE_EMPTY ' '
#define TYPE_KING 1
#define TYPE_NORMAL 0
struct board_square {
    int type;
    char piece_color;
};

// Prints out a checkerboard using the provided 2D array as reference.
void print_checkerboard(struct board_square board[BOARD_LENGTH][BOARD_LENGTH]);

int main(void) {

    struct board_square checkerboard[BOARD_LENGTH][BOARD_LENGTH] = {};

    int x = 0;
    int y = 0;

    while (x < BOARD_LENGTH) {
        while (y < BOARD_LENGTH) {
            checkerboard[x][y].piece_color = PIECE_EMPTY;
            checkerboard[x][y].type = TYPE_NORMAL;
            y++;
        }
        y = 0;
        x++;
    }

    // TODO: Scan in instructions from the user for filling the checkerboard
    //       until EOF given (Ctrl+D)
    // HINT: How do you continuously scan for user input?

    char colour;
    int type;

    printf("Please enter pieces:\n");
    int return_value = scanf("%d %d %c %d", &x, &y, &colour, &type);

    while (return_value > 0) {

        checkerboard[x][y].piece_color = colour;
        checkerboard[x][y].type = type;

        return_value = scanf("%d %d %c %d", &x, &y, &colour, &type);
    }

    // TODO: Pass your checkerboard 2D array to this function call!
    //       Refer to how the function is implemented below for more information
    //       on how the checkerboard is printed.
    // HINT: You need to change REPLACE_ME to your checkerboard 2D array.
    print_checkerboard(checkerboard);

    return 0;
}

///////////////////////////////////////////////////////////////////////////////
//////////////////// DO NOT EDIT THE CODE BELOW THIS LINE! ////////////////////
///////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
// print_checkerboard(): Prints out a checkerboard using the provided 2D array
//                       as reference.
//
// Takes in:
// - `board[BOARD_LENGTH][BOARD_LENGTH]` -- The 2D array containing a
//                                          representation of the checkerboard
//
// Returns: nothing.
void print_checkerboard(struct board_square board[BOARD_LENGTH][BOARD_LENGTH]) {
    int row_index = 0;
    while (row_index < BOARD_LENGTH) {

        // NOTE: Print row dividers of checkerboard
        printf("+-----+-----+-----+-----+-----+-----+-----+-----+\n");
        printf("|");
        
        int column_index = 0;
        while (column_index < BOARD_LENGTH) {
            
            // NOTE: Check that all struct values contain valid input.
            assert(
                board[row_index][column_index].piece_color == PIECE_RED ||
                board[row_index][column_index].piece_color == PIECE_BLACK ||
                board[row_index][column_index].piece_color == PIECE_EMPTY
            );
   
            assert(
                board[row_index][column_index].type == TYPE_KING || 
                board[row_index][column_index].type == TYPE_NORMAL
            );
            
            // NOTE: Print column dividers of checkerboard
            if (board[row_index][column_index].type == TYPE_KING) {
                printf(" %c-K |", board[row_index][column_index].piece_color);
            } else {
                printf("  %c  |", board[row_index][column_index].piece_color);

            }
            
            column_index++;
        }
        
        printf("\n");
        row_index++;
    }
    // NOTE: Print final row divider of checkerboard
    printf("+-----+-----+-----+-----+-----+-----+-----+-----+\n");

    return;
}