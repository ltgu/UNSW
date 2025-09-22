// CS Explorer
// cs_explorer.c
//
// This program was written by Louie T. Gu (z5419487)
// on 25/03/2022
//
// Version 1.0.0 (2022-03-08): Assignment Released.
//
// Explorer game written in C.

#include <stdio.h>

// Additional libraries
#include <stdlib.h>

// Provided constants 
#define SIZE 8
#define PLAYER_STARTING_ROW (SIZE - 1)
#define PLAYER_STARTING_COL 0
#define EMPTY_POINTS 0
#define EMPTY_TYPE 'E'
#define PLAYER_TYPE 'P'
#define MONSTER_TYPE 'M'
#define HEALING_TYPE 'H'
#define BOULDER_TYPE 'B'

// Your constants here

// Limits for point assignment
#define MAX_POINTS 9
#define MIN_POINTS -9

// TRUE/FALSE + LOSE condition
#define TRUE 1
#define FALSE 0
#define LOSE 2

// min and max index for board coords
#define MIN_INDEX 0
#define MAX_INDEX 7

// command definitions
#define QUIT 'q'
#define CHEAT_MAP 'c'
#define MOVE 'm'
#define HEALTH 'h'
#define ATTACK 'a'
#define SQUARE 's'
#define BOULDER 'b'
#define RECTANGLE 'r'
#define HINT 'n'

// movement directions
#define UP 'u'
#define DOWN 'd'
#define LEFT 'l'
#define RIGHT 'r'

// int representation of quadrants
#define LEFT_UP 0
#define LEFT_DOWN 1
#define RIGHT_UP 2
#define RIGHT_DOWN 3

// Axes
#define Y_AXIS 'y'
#define X_AXIS 'x'

// placeholders
#define NOTHING ' '
#define EDGE_QUOTIENT 999

// Provided struct
struct location {
    char occupier;
    int points;
};

// Your structs here
// TODO: maybe convert some of the rows and cols to structs for simplicity

// Provided functions use for game setup
// You do not need to use these functions yourself.
void init_map(struct location map[SIZE][SIZE]);
void place_player_on_starting_location(struct location map[SIZE][SIZE]);

// You will need to use these functions for stage 1.
void print_cheat_map(struct location map[SIZE][SIZE]);
void print_game_play_map(struct location map[SIZE][SIZE]);

// Your functions prototypes here
int validate_coordinates(int row, int col);

// TODO: fix some of these parameters with structs because far out this stuff
// is so messy
void move_player(
    struct location map[SIZE][SIZE], int *row, int *col, 
    int *health, char *last_axis
);

void place_pieces(struct location map[SIZE][SIZE], int pieces);
void get_square(struct location map[SIZE][SIZE]);

void limit_bounds(
    int *y_limit, int *x_limit, int row, int col,
    int side_length, char direction_x, char direction_y
);

void clamp_coordinates(int *row, int *col);

int check_win(
    struct location map[SIZE][SIZE], int player_row, int player_col,
    int health, int boulder_dropped
);

int drop_boulder(struct location map[SIZE][SIZE]);

int get_surrounded(
    struct location map[SIZE][SIZE],
    int player_row, int player_col
);

void get_rect(struct location map[SIZE][SIZE]);
char get_bounds(int *start_row, int *end_row, int *start_col, int *end_col);
int recommend_move(struct location map[SIZE][SIZE], int row, int col);

void get_starting_coord(
    int row, int col, int *row_up, int *row_down, 
    int *col_up, int *col_down
);

int get_danger(
    struct location map[SIZE][SIZE], int start_row, int start_col,
    char direction_y, char direction_x, int size
);

void calculate_danger_up_left(
    struct location map[SIZE][SIZE], int start_row, int start_col,
    int y_limit, int x_limit, int *monster_points, 
    int *healing_points, int *boulders, int *locations
);

void calculate_danger_up_right(
    struct location map[SIZE][SIZE], int start_row, int start_col,
    int y_limit, int x_limit, int *monster_points, 
    int *healing_points, int *boulders, int *locations
);

void calculate_danger_down_left(
    struct location map[SIZE][SIZE], int start_row, int start_col,
    int y_limit, int x_limit, int *monster_points, 
    int *healing_points, int *boulders, int *locations
);

void calculate_danger_down_right(
    struct location map[SIZE][SIZE], int start_row, int start_col,
    int y_limit, int x_limit, int *monster_points, 
    int *healing_points, int *boulders, int *locations
);

void attack(
    struct location map[SIZE][SIZE], int player_row, 
    int player_col, char last_axis
);

void select_movement(
    struct location map[SIZE][SIZE], int moved[SIZE][SIZE], 
    int player_row, int player_col, int row, int col, char last_axis
);

void monster_move_left (
    struct location map[SIZE][SIZE], int moved[SIZE][SIZE], 
    int row, int col, int y_dif, int x_dif
);

void monster_move_right (
    struct location map[SIZE][SIZE], int moved[SIZE][SIZE], 
    int row, int col, int y_dif, int x_dif
);

void monster_move_up (
    struct location map[SIZE][SIZE], int moved[SIZE][SIZE], 
    int row, int col, int y_dif, int x_dif
);

void monster_move_down (
    struct location map[SIZE][SIZE], int moved[SIZE][SIZE], 
    int row, int col, int y_dif, int x_dif
);

int main(void) {

    struct location map[SIZE][SIZE];
    init_map(map);

    printf("Welcome Explorer!!\n");
    printf("How many game pieces are on the map?\n");
    
    // code to scan in the number of game pieces here.
    int pieces = 0;
    printf("Enter the details of game pieces:\n");
    scanf(" %d", &pieces);

    // code to scan in the details of each game piece and place them
    // on the map
    place_pieces(map, pieces);

    // After the game pieces have been added to the map print out the map
    print_game_play_map(map);
    printf("\nEXPLORE!\n");
    printf("Enter command: ");
    
    // player's position, health, and last moved axis
    int row = MAX_INDEX;
    int col = MIN_INDEX;
    int health = 10;
    char last_axis = Y_AXIS;

    // game state variables
    int game = TRUE;
    int win_state = FALSE;
    int boulder_dropped = FALSE; 
    
    //keep scanning in commands from the user until the user presses ctrl + d
    char command;
    int return_value = scanf(" %c", &command);

    // game loop
    while (return_value == TRUE && game == TRUE) {

        if (command == CHEAT_MAP) {
            print_cheat_map(map);
        }
        else if (command == QUIT) {
            game = FALSE;
            printf("Exiting Program!\n");
        }
        else if (command == MOVE) {            
            move_player(map, &row, &col, &health, &last_axis);
        }
        else if (command == HEALTH) {
            printf("Your player is at (%d, %d) with a health of %d.\n", 
            row, col, health);
        }
        else if (command == SQUARE) {
            get_square(map);
        }
        else if (command == BOULDER) {
            boulder_dropped = drop_boulder(map);
        }
        else if (command == RECTANGLE) {
            get_rect(map);
        }
        else if (command == HINT) {
            int best_move = recommend_move(map, row, col);
            if (best_move == LEFT_UP) {
                printf("Left Up\n");
            }
            else if (best_move == LEFT_DOWN) {
                printf("Left Down\n");
            }
            else if (best_move == RIGHT_UP) {
                printf("Right Up\n");
            }
            else if (best_move == RIGHT_DOWN) {
                printf("Right Down\n");
            }
        }
        else if (command == ATTACK) {
            attack(map, row, col, last_axis);
            health = map[row][col].points;
        }

        if (game == TRUE) {
            print_game_play_map(map);
            win_state = check_win(map, row, col, health, boulder_dropped);

            if (win_state == TRUE) {
                printf("GAME WON!\n");
                game = FALSE;
            }
            else if (win_state == LOSE) {
                printf("GAME LOST!\n");
                game = FALSE;
            }
            else {
                printf("Enter command: ");
                return_value = scanf(" %c", &command);
            }

        }

    }
    
    return 0;
}


////////////////////////////////////////////////////////////////////////////////
///////////////////////////// ADDITIONAL FUNCTIONS /////////////////////////////
////////////////////////////////////////////////////////////////////////////////

// validates coordinates are within the board
int validate_coordinates(int row, int col) {
    
    if (row <= MAX_INDEX && col <= MAX_INDEX) {

        if (row >= MIN_INDEX && col >= MIN_INDEX) {
            return TRUE;
        }
        else {
            return FALSE;
        }

    }
    else {

        return FALSE;

    }

}

// place the user specified pieces on the board
void place_pieces(struct location map[SIZE][SIZE], int pieces) {
    
    int i;
    for (i = 0; i < pieces; i++) {
        int points = 0;
        int row = MIN_INDEX;
        int col = MIN_INDEX;
        struct location piece; 
        scanf(" %d %d %d", &points, &row, &col);

        // validate data ranges and verify not on player spot
        if (validate_coordinates(row, col) == TRUE &&
        map[row][col].occupier != PLAYER_TYPE ) {

            if (points > 0 && points <= MAX_POINTS) {
                piece.occupier = HEALING_TYPE;
                piece.points = points;
                map[row][col] = piece;
            }
            else if (points == 0) {
                piece.occupier = BOULDER_TYPE;
                piece.points = points;
                map[row][col] = piece;
            }
            else if (points < 0 && points >= MIN_POINTS) {
                piece.occupier = MONSTER_TYPE;
                piece.points = points;
                map[row][col] = piece;
            }

        }
    }

}

// TODO: ideally have some kind of pointer variable or something
// linking to map[*row][*col] etc. etc.

// TODO: split into 2 functions to keep under 50 lines whilst
// maintaining spaced lines for readability

// 1511 style was throwing a fit about these pointers and operations
// unless I put a space like map[*row + 1] [*col] which looks very
// cursed and wrong to me.

// move player in direction if there is no boulder and adjust health accordingly
void move_player(struct location map[SIZE][SIZE],
int *row, int *col, int *health, char *last_axis) {
    char direction;
    scanf(" %c", &direction);
    if (direction == UP && *row - 1 >= MIN_INDEX) {
        if (map[*row - 1] [*col].occupier != BOULDER_TYPE) {
            *health += map[*row - 1] [*col].points;
            map[*row - 1] [*col].occupier = PLAYER_TYPE;
            map[*row - 1] [*col].points = *health;
            map[*row][*col].occupier = EMPTY_TYPE;
            map[*row][*col].points = 0;
            *row -= 1;
        }
        *last_axis = Y_AXIS;
    }
    else if (direction == DOWN && *row + 1 <= MAX_INDEX) {
        if (map[*row + 1] [*col].occupier != BOULDER_TYPE) {
            *health += map[*row + 1] [*col].points;
            map[*row + 1] [*col].occupier = PLAYER_TYPE;
            map[*row + 1] [*col].points = *health;
            map[*row][*col].occupier = EMPTY_TYPE;
            map[*row][*col].points = 0;
            *row += 1;
        }
        *last_axis = Y_AXIS;
    }
    else if (direction == LEFT && *col - 1 >= MIN_INDEX) {
        if (map[*row][*col - 1].occupier != BOULDER_TYPE) {
            *health += map[*row][*col - 1].points;
            map[*row][*col - 1].occupier = PLAYER_TYPE;
            map[*row][*col - 1].points = *health;
            map[*row][*col].occupier = EMPTY_TYPE;
            map[*row][*col].points = 0;
            *col -= 1;
        }  
        *last_axis = X_AXIS;
    }
    else if (direction == RIGHT && *col + 1 <= MAX_INDEX) {
        if (map[*row][*col + 1].occupier != BOULDER_TYPE) {
            *health += map[*row] [*col + 1].points;
            map[*row][*col + 1].occupier = PLAYER_TYPE;
            map[*row][*col + 1].points = *health;
            map[*row][*col].occupier = EMPTY_TYPE;
            map[*row][*col].points = 0;
            *col += 1;
        }  
        *last_axis = X_AXIS;
    }
}

// calculate points within a specified square on the map
void get_square(struct location map[SIZE][SIZE]) {

    int row;
    int col;
    int size;
    char type;

    scanf("%d %d %d %c", &row, &col, &size, &type);

    int x;
    int y;
    int sum = 0;
    int side_length = size/2;

    // clamp coordinates to be valid
    clamp_coordinates(&row, &col);

    // limits to stay within board bounds
    int y_limit;
    int x_limit;

    limit_bounds(&y_limit, &x_limit, row, col, side_length, RIGHT, DOWN);

    // iterate through every column in every row within the range and sum points
    for (y = row; y <= y_limit; y++) {

        for (x = col; x <= x_limit; x++) {

            if (map[y][x].occupier == type) {
                sum += map[y][x].points;
            }

        }

    }

    // split mainly to stay within 80 characters.
    if (type == MONSTER_TYPE) {
        printf("Monsters ");
    }
    else if (type == HEALING_TYPE) {
        printf("Healing Potions ");
    }

    printf("in this section could apply %d health points.\n", sum);

}

// limit x and y boundaries to the board depending on direction
void limit_bounds(int *y_limit, int *x_limit, int row, int col,
int side_length, char direction_x, char direction_y) {

    // get y limit
    if (direction_y == DOWN) {
        if (row + side_length <= MAX_INDEX) {
            *y_limit = row + side_length;
        }
        else {
            *y_limit = MAX_INDEX;
        }
    }
    else if (direction_y == UP) {
        if (row - side_length >= MIN_INDEX) {
            *y_limit = row - side_length;
        }
        else {
            *y_limit = MIN_INDEX;
        }
    }

    // get x limit
    if (direction_x == RIGHT) {
        if (col + side_length <= MAX_INDEX) {
            *x_limit = col + side_length;
        }
        else {
            *x_limit = MAX_INDEX;
        }
    }
    else if (direction_x == LEFT) {
        if (col - side_length >= MIN_INDEX) {
            *x_limit = col - side_length;
        }
        else {
            *x_limit = MIN_INDEX;
        }
    }

}

// clamp values to be within board range
void clamp_coordinates(int *row, int *col) {

    if (*row < MIN_INDEX) {
        *row = MIN_INDEX;
    }
    else if (*row > MAX_INDEX) {
        *row = MAX_INDEX;
    }

    if (*col < MIN_INDEX) {
        *col = MIN_INDEX;
    }
    else if (*col > MAX_INDEX) {
        *col = MAX_INDEX;
    }
    
}

// Check if game has been won
int check_win(struct location map[SIZE][SIZE], int player_row, int player_col,
int health, int boulder_dropped) {

    int row;
    int col;

    // win/lose conditions
    int won = TRUE;
    int surrounded = get_surrounded(map, player_row, player_col);

    // lose if health <= 0 or surrounded by boulder 
    // or if boulder dropped on player
    if (health <= 0 || surrounded == TRUE || boulder_dropped == TRUE) {
        won = LOSE;
    }

    // check if player won
    // iterates through every square to see if a monster still exists
    for (row = MIN_INDEX; row < SIZE; row++) {

        for (col = MIN_INDEX; col < SIZE; col++) {

            if (map[row][col].occupier == MONSTER_TYPE && won != LOSE) {
                won = FALSE;
            }

        }

    }

    return won;

}

// check if player is surrounded by boulder
int get_surrounded(struct location map[SIZE][SIZE], 
int player_row, int player_col) {

    // variables for the items surrounding the player
    char above = NOTHING;
    char below = NOTHING;
    char left = NOTHING;
    char right = NOTHING;

    // check if you are on the edges of map and treat them as a boulder if so
    // top edge
    if (player_row == MIN_INDEX) {
        above = 'B';
    }
    else if (player_row == MAX_INDEX) {
        below = 'B';
    }

    //side edges
    if (player_col == MIN_INDEX) {
        left = 'B';
    }
    else if (player_col == MAX_INDEX) {
        right = 'B';
    }

    // get the items in the other surrounding sides
    if (above == NOTHING) {
        above = map[player_row - 1][player_col].occupier;
    }
    
    if (below == NOTHING) {
        below = map[player_row + 1][player_col].occupier;
    }

    if (left == NOTHING) {
        left = map[player_row][player_col - 1].occupier;
    }

    if (right == NOTHING) {
        right = map[player_row][player_col + 1].occupier;
    }

    if (above == BOULDER_TYPE && below == BOULDER_TYPE
    && left == BOULDER_TYPE && right == BOULDER_TYPE) {
        return TRUE;
    }
    else {
        return FALSE;
    }

}

// drop some boulders
int drop_boulder(struct location map[SIZE][SIZE]) {
    int row;
    int col;
    scanf("%d %d", &row, &col);

    clamp_coordinates(&row, &col);

    // return TRUE if player is dead by boulder
    if (map[row][col].occupier == PLAYER_TYPE) {
        return TRUE;
    }
    else {
        map[row][col].occupier = BOULDER_TYPE;
        map[row][col].points = 0;
        return FALSE;
    }

}

// calculate points within a specified rectangle on the board
void get_rect(struct location map[SIZE][SIZE]) {

    // get the corners of the rectangle and determine the bounds
    int start_row;
    int end_row;
    int start_col;
    int end_col;
    char type = get_bounds(&start_row, &end_row, &start_col, &end_col);

    int x;
    int y;
    int sum = 0;

    // iterate through the squares within the rectangle bounds and
    // sum up the points
    for (y = start_row; y <= end_row; y++) {

        for (x = start_col; x <= end_col; x++) {

            if (map[y][x].occupier == type) {
                sum += map[y][x].points;
            }

        }

    }

    // split mainly to stay within 80 characters.
    if (type == MONSTER_TYPE) {
        printf("Monsters ");
    }
    else if (type == HEALING_TYPE) {
        printf("Healing Potions ");
    }

    printf("in this section could apply %d health points.\n", sum);

}

// get start and end column for rectangle and return type of piece to search
char get_bounds(int *start_row, int *end_row, int *start_col, int *end_col) {
    
    int row_1;
    int row_2;
    int col_1;
    int col_2;
    char type;
    
    scanf("%d %d %d %d %c", &row_1, &col_1, &row_2, &col_2, &type);
    
    clamp_coordinates(&row_1, &col_1);
    clamp_coordinates(&row_2, &col_2);

    // get start and end rows, making the smaller row the start
    if (row_1 < row_2) {
        *start_row = row_1;
        *end_row = row_2;
    }
    else {
        *start_row = row_2;
        *end_row = row_1;
    }

    // get start and end columns making the smaller col the start
    if (col_1 < col_2) {
        *start_col = col_1;
        *end_col = col_2;
    }
    else {
        *start_col = col_2;
        *end_col = col_1;
    }

    return type;
}

// provide hint for next move based on "danger quotient"
int recommend_move(struct location map[SIZE][SIZE], int row, int col) {

    // danger quotients
    int left_up;
    int left_down;
    int right_up;
    int right_down;
    
    // size of area to search
    int size;
    scanf("%d", &size);

    // get the starting coordinates to ensure area is within bounds
    int row_up;
    int row_down;
    int col_left;
    int col_right;
    get_starting_coord(row, col, &row_up, &row_down, &col_left, &col_right);

    // calculate quotients of each section
    left_up = get_danger(map, row_up, col_left, UP, LEFT, size);
    left_down = get_danger(map, row_down, col_left, DOWN, LEFT, size);
    right_up = get_danger(map, row_up, col_right, UP, RIGHT, size);
    right_down = get_danger(map, row_down, col_right, DOWN, RIGHT, size);

    // identify lowest quotient, with the order of comparison determined by
    // preferred priority.
    int best_score = left_up;
    int best_move = LEFT_UP;

    if (left_down < best_score) {
        best_score = left_down;
        best_move = LEFT_DOWN;
    }

    if (right_up < best_score) {
        best_score = right_up;
        best_move = RIGHT_UP;
    }

    if (right_down < best_score) {
        best_score = right_down;
        best_move = RIGHT_DOWN;
    }

    printf("The recommended move is: ");
    return best_move;

}

// get starting coordinates for danger quotient calculations
void get_starting_coord(int row, int col, int *row_up, int *row_down,
int *col_left, int *col_right) {

    // starting row for left and right up
    if (row > MIN_INDEX) {
        *row_up = row - 1;
    }
    else {
        *row_up = row;
    }

    // starting row for left and right down
    if (row < MAX_INDEX) {
        *row_down = row + 1;
    }
    else {
        *row_down = row;
    }

    // starting column for left up and down
    if (col > MIN_INDEX) {
        *col_left = col - 1;
    }
    else {
        *col_left = col;
    }

    // starting column for right up and down
    if (col < MAX_INDEX) {
        *col_right = col + 1;
    }
    else {
        *col_right = col;
    }

}

// TODO: shrink this bad boi
// calculate danger quotient of each area
int get_danger(struct location map[SIZE][SIZE], int start_row, int start_col,
char direction_y, char direction_x, int size) {
    // limit max x and y index to boundaries of the board
    int y_limit;
    int x_limit;
    limit_bounds(&y_limit, &x_limit, start_row, start_col,
    size, direction_x, direction_y);

    int monster_points = 0;
    int healing_points = 0;
    int boulders = 0;
    int locations = 0;
    int edge = FALSE;

    // check if it's a corner/edge
    if ((start_row == MIN_INDEX && direction_y == UP)
    || (start_row == MAX_INDEX && direction_y == DOWN)
    || (start_col == MIN_INDEX && direction_x == LEFT)
    || (start_col == MAX_INDEX && direction_y == RIGHT)) {
        edge = TRUE;
    }

    // get danger quotients of each section
    if (edge == FALSE) {
        if (direction_y == UP && direction_x == LEFT) {
            calculate_danger_up_left(map, start_row, start_col, y_limit, 
            x_limit, &monster_points, &healing_points, &boulders, &locations);
        }
        else if (direction_y == UP && direction_x == RIGHT) {
            calculate_danger_up_right(map, start_row, start_col, y_limit, 
            x_limit, &monster_points, &healing_points, &boulders, &locations);
        }
        else if (direction_y == DOWN && direction_x == LEFT) {
            calculate_danger_down_left(map, start_row, start_col, y_limit, 
            x_limit, &monster_points, &healing_points, &boulders, &locations);
        }
        else if (direction_y == DOWN && direction_x == RIGHT) {
            calculate_danger_down_right(map, start_row, start_col, y_limit, 
            x_limit, &monster_points, &healing_points, &boulders, &locations);
        }
    }

    // placeholder for if no valid moves available
    int danger_quotient = EDGE_QUOTIENT;
    if (locations != 0) {
        danger_quotient = (monster_points * -1 - healing_points) / 
        (locations - boulders);
    }
    return danger_quotient;
}

// calculate danger quotient of upper left
void calculate_danger_up_left(struct location map[SIZE][SIZE], int start_row, 
int start_col, int y_limit, int x_limit, int *monster_points, 
int *healing_points, int *boulders, int *locations) {

    int y;
    int x;

    // iterate through the squares within the range and tally squares and 
    // boulders and sum monster and healing points.
    for (y = start_row; y >= y_limit; y--) {
        for (x = start_col; x >= x_limit; x--) {

            if (map[y][x].occupier == MONSTER_TYPE) {
                *monster_points += map[y][x].points;
            }
            else if (map[y][x].occupier == HEALING_TYPE) {
                *healing_points += map[y][x].points;
            }
            else if (map[y][x].occupier == BOULDER_TYPE) {
                *boulders += 1;
            }

            *locations += 1;

        }
    }

}

// calculate danger quotient of upper right
void calculate_danger_up_right(struct location map[SIZE][SIZE], int start_row, 
int start_col, int y_limit, int x_limit, int *monster_points, 
int *healing_points, int *boulders, int *locations) {

    int y;
    int x;

    // iterate through the squares within the range and tally squares and 
    // boulders and sum monster and healing points.
    for (y = start_row; y >= y_limit; y--) {
        for (x = start_col; x <= x_limit; x++) {

            if (map[y][x].occupier == MONSTER_TYPE) {
                *monster_points += map[y][x].points;
            }
            else if (map[y][x].occupier == HEALING_TYPE) {
                *healing_points += map[y][x].points;
            }
            else if (map[y][x].occupier == BOULDER_TYPE) {
                *boulders += 1;
            }

            *locations += 1;

        }
    }

}

// calculate danger quotient of lower left
void calculate_danger_down_left(struct location map[SIZE][SIZE], int start_row, 
int start_col, int y_limit, int x_limit, int *monster_points, 
int *healing_points, int *boulders, int *locations) {

    int y;
    int x;

    // iterate through the squares within the range and tally squares and 
    // boulders and sum monster and healing points.
    for (y = start_row; y <= y_limit; y++) {
        for (x = start_col; x >= x_limit; x--) {

            if (map[y][x].occupier == MONSTER_TYPE) {
                *monster_points += map[y][x].points;
            }
            else if (map[y][x].occupier == HEALING_TYPE) {
                *healing_points += map[y][x].points;
            }
            else if (map[y][x].occupier == BOULDER_TYPE) {
                *boulders += 1;
            }

            *locations += 1;

        }
    }

}

// calculate danger quotient of lower right
void calculate_danger_down_right(struct location map[SIZE][SIZE], int start_row, 
int start_col, int y_limit, int x_limit, int *monster_points, 
int *healing_points, int *boulders, int *locations) {

    int y;
    int x;

    // iterate through the squares within the range and tally squares and 
    // boulders and sum monster and healing points.
    for (y = start_row; y <= y_limit; y++) {
        for (x = start_col; x <= x_limit; x++) {

            if (map[y][x].occupier == MONSTER_TYPE) {
                *monster_points += map[y][x].points;
            }
            else if (map[y][x].occupier == HEALING_TYPE) {
                *healing_points += map[y][x].points;
            }
            else if (map[y][x].occupier == BOULDER_TYPE) {
                *boulders += 1;
            }
            
            *locations += 1;

        }
    }

}

// moves the monsters that are attacking
void attack(struct location map[SIZE][SIZE], int player_row, 
int player_col, char last_axis) {

    int y;
    int x;

    // array of entire board to keep track of who has been moved to avoid
    // double movements
    int moved[SIZE][SIZE] = {FALSE};

    for (y = MIN_INDEX; y < SIZE; y++) {

        for (x = MIN_INDEX; x < SIZE; x++) {
            
            if (moved[y][x] == FALSE && map[y][x].occupier == MONSTER_TYPE) {
                select_movement(map, moved, player_row, player_col, 
                y, x, last_axis);
            }

        }

    }

}

void select_movement(struct location map[SIZE][SIZE], int moved[SIZE][SIZE], 
int player_row, int player_col, int row, int col, char last_axis) {

    int x_dif = col - player_col;
    int y_dif = row - player_row;
    char axis = last_axis;

    // select which direction to move based on distance from player of each axis
    // use last player moved axis if difference is the same
    if (abs(x_dif) > abs(y_dif)) {
        axis = X_AXIS;
    }
    else if (abs(x_dif) < abs(y_dif)) {
        axis = Y_AXIS;
    }
    else {
        axis = last_axis;
    }

    if (axis == Y_AXIS) {
        if (y_dif > 0 && moved[row][col] == 0) {
            monster_move_up(map, moved, row, col, y_dif, x_dif);
        }
        else if (y_dif < 0 && moved[row][col] == 0) {
            monster_move_down(map, moved, row, col, y_dif, x_dif);
        }
    }
    else {
        if (x_dif > 0 && moved[row][col] == 0) {
            monster_move_left(map, moved, row, col, y_dif, x_dif);
        }
        else if (x_dif < 0 && moved[row][col] == 0) {
            monster_move_right(map, moved, row, col, y_dif, x_dif);
        }
        
    }

}

// TODO:
// these will definitely infinite loop if a monster is surrounded by boulders,
// assuming the user isn't stupid enough to do that for now, needs to be
// addressed later.

// move monster to the left
void monster_move_left (struct location map[SIZE][SIZE], int moved[SIZE][SIZE], 
int row, int col, int y_dif, int x_dif) {

    // move monster if there's no boulder in new spot
    if (map[row][col - 1].occupier != BOULDER_TYPE) {
        map[row][col - 1].points += map[row][col].points;

        // update occupiers unless there is player in new spot, 
        // and update points
        if (map[row][col - 1].occupier != PLAYER_TYPE) {

            if (map[row][col - 1].points > 0) {
                map[row][col - 1].occupier = HEALING_TYPE;
            }
            else if (map[row][col - 1].points < 0) {
                map[row][col - 1].occupier = MONSTER_TYPE;
            }
            else {
                map[row][col - 1].occupier = BOULDER_TYPE;
            }

        }

        // mark squares as moved
        map[row][col].occupier = EMPTY_TYPE;
        map[row][col].points = EMPTY_POINTS;
        moved[row][col] = 1;
        moved[row][col - 1] = 1;
    }

    // try a different direction if blocked by boulder
    else if (y_dif > 0) {

        if (map[row - 1][col].occupier != BOULDER_TYPE) {
            monster_move_up (map, moved, row, col, y_dif, x_dif);
        }

    }
    else if (y_dif < 0) {

        if (map[row + 1][col].occupier != BOULDER_TYPE) {
            monster_move_down (map, moved, row, col, y_dif, x_dif);
        }

    }
        
}

// move monster to the right
void monster_move_right (struct location map[SIZE][SIZE], int moved[SIZE][SIZE], 
int row, int col, int y_dif, int x_dif) { 

    // move monster if there's no boulder in new spot
    if (map[row][col + 1].occupier != BOULDER_TYPE) {
        map[row][col + 1].points += map[row][col].points;

        // update occupiers unless there is player in new spot, 
        // and update points
        if (map[row][col + 1].occupier != PLAYER_TYPE) {

            if (map[row][col + 1].points > 0) {
                map[row][col + 1].occupier = HEALING_TYPE;
            }
            else if (map[row][col + 1].points < 0) {
                map[row][col + 1].occupier = MONSTER_TYPE;
            }
            else {
                map[row][col + 1].occupier = BOULDER_TYPE;
            }

        }

        // mark squares as moved
        map[row][col].occupier = EMPTY_TYPE;
        map[row][col].points = EMPTY_POINTS;
        moved[row][col] = 1;
        moved[row][col + 1] = 1;
    }
    // try other movement if blocked by boulder
    else if (y_dif > 0) {

        if (map[row - 1][col].occupier != BOULDER_TYPE) {
            monster_move_up (map, moved, row, col, y_dif, x_dif);
        }

    }
    else if (y_dif < 0) {

        if (map[row + 1][col].occupier != BOULDER_TYPE) {
            monster_move_down (map, moved, row, col, y_dif, x_dif);
        }

    }
}


// move monster up
void monster_move_up (struct location map[SIZE][SIZE], int moved[SIZE][SIZE], 
int row, int col, int y_dif, int x_dif) { 

    // move monster if there's no boulder in new spot
    if (map[row - 1][col].occupier  != BOULDER_TYPE) {
        map[row - 1][col].points += map[row][col].points;

        // update occupiers unless there is player in new spot, 
        // and update points
        if (map[row - 1][col].occupier != PLAYER_TYPE) {

            if (map[row - 1][col].points > 0) {
                map[row - 1][col].occupier = HEALING_TYPE;
            }
            else if (map[row - 1][col].points < 0) {
                map[row - 1][col].occupier = MONSTER_TYPE;
            }
            else {
                map[row - 1][col].occupier = BOULDER_TYPE;
            }

        }

        // mark squares as moved
        map[row][col].occupier = EMPTY_TYPE;
        map[row][col].points = EMPTY_POINTS;
        moved[row][col] = 1;
        moved[row - 1][col] = 1;
    }
    // try different direction if blocked by boulder
    else if (x_dif > 0) {

        if (map[row][col - 1].occupier != BOULDER_TYPE) {
            monster_move_left (map, moved, row, col, y_dif, x_dif);
        }

    }
    else if (x_dif < 0) {

        if (map[row][col + 1].occupier != BOULDER_TYPE) {
            monster_move_right (map, moved, row, col, y_dif, x_dif);
        }

    }
}

// move monster down
void monster_move_down (struct location map[SIZE][SIZE], int moved[SIZE][SIZE], 
int row, int col, int y_dif, int x_dif) { 

    // move monster if there's no boulder in new spot
    if (map[row + 1][col].occupier  != BOULDER_TYPE) {
        map[row + 1][col].points += map[row][col].points;

        // update occupiers unless there is player in new spot, 
        // and update points
        if (map[row + 1][col].occupier != PLAYER_TYPE) {

            if (map[row + 1][col].points > 0) {
                map[row + 1][col].occupier = HEALING_TYPE;
            }
            else if (map[row + 1][col].points < 0) {
                map[row + 1][col].occupier = MONSTER_TYPE;
            }
            else {
                map[row + 1][col].occupier = BOULDER_TYPE;
            }
        
        }

        // mark squares as moved
        map[row][col].occupier = EMPTY_TYPE;
        map[row][col].points = EMPTY_POINTS;
        moved[row][col] = 1;
        moved[row + 1][col] = 1;

    }
    // try different axis if blocked by boulder
    else if (x_dif > 0) {

        if (map[row][col - 1].occupier != BOULDER_TYPE) {
            monster_move_left (map, moved, row, col, y_dif, x_dif);
        }

    }
    else if (x_dif < 0) {

        if (map[row][col + 1].occupier != BOULDER_TYPE) {
            monster_move_right (map, moved, row, col, y_dif, x_dif);
        }

    }
}


////////////////////////////////////////////////////////////////////////////////
////////////////////////////// PROVIDED FUNCTIONS //////////////////////////////
/////////////////////////// (DO NOT EDIT BELOW HERE) ///////////////////////////
////////////////////////////////////////////////////////////////////////////////

// Provided Function
// Initalises all elements on the map to be empty to prevent access errors.
void init_map(struct location map[SIZE][SIZE]) {
    int row = 0;
    while (row < SIZE) {
        int col = 0;
        while (col < SIZE) {
            struct location curr_loc;
            curr_loc.occupier = EMPTY_TYPE;
            curr_loc.points = EMPTY_POINTS;
            map[row][col] = curr_loc;
            col++;
        }
        row++;
    }

    place_player_on_starting_location(map);
}

// Provided Function
// Places the player in the bottom left most location.
void place_player_on_starting_location(struct location map[SIZE][SIZE]) {
    map[PLAYER_STARTING_ROW][PLAYER_STARTING_COL].occupier = PLAYER_TYPE;
}

// Provided Function
// Prints out map with alphabetic values. Monsters are represented with 'M',
// healing potions in 'H', boulders with 'B' and the player with 'P'.
void print_game_play_map(struct location map[SIZE][SIZE]) {
    printf(" -----------------\n");
    int row = 0;
    while (row < SIZE) {
        printf("| ");
        int col = 0;
        while (col < SIZE) {
            if (map[row][col].occupier == EMPTY_TYPE) {
                printf("- ");
            } else {
                printf("%c ", map[row][col].occupier);
            }
            col++;
        }
        printf("|\n");
        row++;
    }
    printf(" -----------------\n");
}

// Provided Function
// Prints out map with numerical values. Monsters are represented in red,
// healing potions in blue, boulder in green and the player in yellow.
//
// We use some functionality you have not been taught to make sure that
// colours do not appear during testing.
void print_cheat_map(struct location map[SIZE][SIZE]) {

    printf(" -----------------\n");
    int row = 0;
    while (row < SIZE) {
        printf("| ");
        int col = 0;
        while (col < SIZE) {
            if (map[row][col].occupier == PLAYER_TYPE) {
                // print the player in purple
                // ----------------------------------------
                // YOU DO NOT NEED TO UNDERSTAND THIS CODE.
                #ifndef NO_COLORS
                printf("\033[1;35m");
                #endif
                // ----------------------------------------
                printf("%c ", PLAYER_TYPE);
            } else if (map[row][col].occupier == HEALING_TYPE) {
                // print healing potion in green
                // ----------------------------------------
                // YOU DO NOT NEED TO UNDERSTAND THIS CODE.
                #ifndef NO_COLORS
                printf("\033[1;32m");
                #endif
                // ----------------------------------------
                printf("%d ", map[row][col].points);
            } else if (map[row][col].occupier == MONSTER_TYPE) {
                // print monsters in red
                // ----------------------------------------
                // YOU DO NOT NEED TO UNDERSTAND THIS CODE.
                #ifndef NO_COLORS
                printf("\033[1;31m");
                #endif
                // ----------------------------------------
                printf("%d ", -map[row][col].points);
            } else if (map[row][col].occupier == BOULDER_TYPE) {
                // print boulder in blue
                // ----------------------------------------
                // YOU DO NOT NEED TO UNDERSTAND THIS CODE.
                #ifndef NO_COLORS
                printf("\033[1;34m");
                #endif
                // ----------------------------------------
                printf("%d ", map[row][col].points);
            } else {
                // print empty squares in the default colour
                printf("- ");
            }
            // ----------------------------------------
            // YOU DO NOT NEED TO UNDERSTAND THIS CODE.
            // reset the colour back to default
            #ifndef NO_COLORS
            printf("\033[0m");
            #endif
            // ----------------------------------------
            col++;
        }
        printf("|\n");
        row++;
    }
    printf(" -----------------\n");
}

