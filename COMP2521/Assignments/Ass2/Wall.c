// COMP2521 Assignment 2 - Bouldering
//
// This file is an implementation of the Wall ADT
//
// Author:
// Louie Gu (z5419487@ad.unsw.edu.au)
//
// Written: 18/04/2023

// Implementation of the Wall ADT

#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "Wall.h"

static int compareRocks(const void *ptr1, const void *ptr2);
static double getDistance(int r1, int c1, int r2, int c2);
static bool isEmpty(struct rock r);

struct wall {
    int height;
    int width;
    int nV;
    struct rock **rocks;
};

/**
 * Creates a new blank wall with the given dimensions
 */
Wall WallNew(int height, int width) {
    Wall w = malloc(sizeof(*w));
    if (w == NULL) {
        fprintf(stderr, "Could not allocate new wall.\n");
        exit(EXIT_FAILURE);
    }
    w->height = height;
    w->width = width;
    w->nV = 0;
    w->rocks = malloc(height * sizeof(struct rock *));
    if (w->rocks == NULL) {
        fprintf(stderr, "Could not allocate column of rocks.\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < height; i++) {
        w->rocks[i] = malloc(width * sizeof(struct rock));
        if (w->rocks[i] == NULL) {
            fprintf(stderr, "Could not allocate row of rocks.\n");
            exit(EXIT_FAILURE);
        }
    }
    struct rock r = {
        .row = -1,
        .col = -1,
        .colour = 0
    };
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            w->rocks[i][j] = r;
        }
    }
    return w;
}

/**
 * Frees all memory allocated to the wall 
 */
void WallFree(Wall w) {
    // GraphFree() from lab08 Graph.c
    for (int i = 0; i < w->height; i++) {
        free(w->rocks[i]);
    }
    free(w->rocks);
    free(w);
}

/**
 * Returns the height of the wall
 */
int WallHeight(Wall w) {
    return w->height;
}

/**
 * Returns the width of the wall
 */
int WallWidth(Wall w) {
    return w->width;
}

/**
 * Adds a rock to the wall
 * If there is already a rock at the given coordinates, replaces it
 */
void WallAddRock(Wall w, struct rock rock) {
    if (isEmpty(w->rocks[rock.row][rock.col])) w->nV++;
    w->rocks[rock.row][rock.col] = rock;
}

/**
 * Returns the number of rocks on the wall
 */
int WallNumRocks(Wall w) {
    return w->nV;
}

// Checks if it is empty rock
static bool isEmpty(struct rock r) {
    return (r.col == -1 && r.row == -1);
}

/**
 * Stores all rocks on the wall in the given `rocks` array and returns
 * the number of rocks stored. Assumes that the array is at least as
 * large as the number of rocks on the wall.
 */
 // O(n^2)
int WallGetAllRocks(Wall w, struct rock rocks[]) {
    int count = 0;
    for (int i = 0; i < w->height; i++) {
        for (int j = 0; j < w->width; j++) {
            if (!isEmpty(w->rocks[i][j])) {
                rocks[count] = w->rocks[i][j];
                count++;
            }
        }
    }
    return count;
}

/**
 * Stores all rocks that are within a distance of `dist` from the given
 * coordinates in the given `rocks` array and returns the number of rocks
 * stored. Assumes that the array is at least as large as the number of
 * rocks on the wall.
 */
int WallGetRocksInRange(Wall w, int row, int col, int dist,
                        struct rock rocks[])
{
    int count = 0;
    for (int i = 0; i < w->height; i++) {
        for (int j = 0; j < w->width; j++) {
            int d = getDistance(row, col, w->rocks[i][j].row, w->rocks[i][j].col);
            if (d <= dist && !isEmpty(w->rocks[i][j])) {
                rocks[count] = w->rocks[i][j];
                count++;
            }

        }
    }
    return count;
}

/**
 * Stores all rocks with the colour `colour` that are within a distance
 * of `dist` from the given coordinates in the given `rocks` array and
 * returns the number of rocks stored. Assumes that the array is at
 * least as large as the number of rocks on the wall.
 */
int WallGetColouredRocksInRange(Wall w, int row, int col, int dist,
                                Colour colour, struct rock rocks[])
{
    int count = 0;
    for (int i = 0; i < w->height; i++) {
        for (int j = 0; j < w->width; j++) {
            int d = getDistance(row, col, w->rocks[i][j].row, w->rocks[i][j].col);
            if (d <= dist && w->rocks[i][j].colour == colour && !isEmpty(w->rocks[i][j])) {
                rocks[count] = w->rocks[i][j];
                count++;
            }

        }
    }
    return count;
}

/*
 *  Get straight line distance between 2 rocks (r1, c2) and (r2, c2).
 */
static double getDistance(int r1, int c1, int r2, int c2) {
    return sqrt((r1 - r2)*(r1 - r2) + (c1 - c2)*(c1 - c2));
}

////////////////////////////////////////////////////////////////////////

/**
 * Prints the wall out in a nice format
 * NOTE: DO NOT MODIFY THIS FUNCTION! This function will work once
 *       WallGetAllRocks and all the functions above it work.
 */
void WallPrint(Wall w) {
    int height = WallHeight(w);
    int width = WallWidth(w);
    int numRocks = WallNumRocks(w);
    struct rock *rocks = malloc(numRocks * sizeof(struct rock));
    WallGetAllRocks(w, rocks);
    qsort(rocks, numRocks, sizeof(struct rock), compareRocks);

    int i = 0;
    for (int y = height; y >= 0; y--) {
        for (int x = 0; x <= width; x++) {
            if ((y == 0 || y == height) && (x == 0 || x % 5 == 0)) {
                printf("+ ");
            } else if ((x == 0 || x == width) && (y == 0 || y % 5 == 0)) {
                printf("+ ");
            } else if (y == 0 || y == height) {
                printf("- ");
            } else if (x == 0 || x == width) {
                printf("| ");
            } else if (i < numRocks && y == rocks[i].row && x == rocks[i].col) {
                char *color;
                switch (rocks[i].colour) {
                    case GREEN: color = "\x1B[32m"; break;
                    case TEAL:  color = "\x1B[96m"; break;
                    case PINK:  color = "\x1B[95m"; break;
                    case RED:   color = "\x1B[91m"; break;
                    default:    color = "\x1B[0m";  break;
                }
                printf("%so %s", color, RESET);
                i++;
            } else {
                printf("\u00B7 ");
            }
        }
        printf("\n");
    }

    free(rocks);
}

static int compareRocks(const void *ptr1, const void *ptr2) {
    struct rock *r1 = (struct rock *)ptr1;
    struct rock *r2 = (struct rock *)ptr2;
    if (r1->row != r2->row) {
        return r2->row - r1->row;
    } else {
        return r1->col - r2->col;
    }
}
