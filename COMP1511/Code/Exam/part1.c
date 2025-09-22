// If you're looking for the part1_q .c files, we are only
// providing them in the exam paper. There is no way to
// download them, but you can copy them yourself if you would like!
//
// You cannot submit this file; please ignore it.
#include <stdio.h>

struct driver {
    char code[3];
    double points;
    struct driver *followed_by;
};

// Inserts a node at the head of the list, and returns the new head.
struct driver *insert_head(struct driver *standings, char code[3], double points);

int main(void) {
    struct driver *standings = NULL;
    standings = insert_head(standings, "NOR", 160.0);
    standings = insert_head(standings, "SAI", 164.5);
    standings = insert_head(standings, "PER", 190.0);
    standings = insert_head(standings, "BOT", 226.0);
    standings = insert_head(standings, "HAM", 387.5);
    standings = insert_head(standings, "VER", 395.5);

    struct driver *current = standings;

    while (current->followed_by != NULL) {
        if (current->points - current->followed_by->points < 10) {
            printf("%s is less than 10 points behind %s.\n", current->followed_by->code, current->code);
        }
        current = current->followed_by;
    }

    return 0;
}