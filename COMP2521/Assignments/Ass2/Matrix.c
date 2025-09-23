// COMP2521 Assignment 2 - Bouldering
//
// This file contains helper functions for creating matrices
//
// Author:
// Louie Gu (z5419487@ad.unsw.edu.au)
//
// Written: 18/04/2023

#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "Wall.h"
#include "Matrix.h"

struct rock **createRockMatrix (Wall w) {
    int height = WallHeight(w);
    int width = WallWidth(w);

    // allocate space for rocks
    struct rock **rocks = malloc(height * sizeof(struct rock *));
    if (rocks == NULL) {
        fprintf(stderr, "Could not allocate column of rocks.\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < height; i++) {
        rocks[i] = malloc(width * sizeof(struct rock));
        if (rocks[i] == NULL) {
            fprintf(stderr, "Could not allocate row of rocks.\n");
            exit(EXIT_FAILURE);
        }
    }

    // empty rock
    struct rock r = {
        .row = -1,
        .col = -1,
        .colour = 0
    };

    // place rocks
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            rocks[i][j] = r;
        }
    }

    return rocks;
}

bool **createBoolMatrix (Wall w) {
    int height = WallHeight(w);
    int width = WallWidth(w);

    bool **matrix = malloc(height * sizeof(bool *));
    if (matrix == NULL) {
        fprintf(stderr, "Could not allocate bool column.\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < height; i++) {
        matrix[i] = malloc(sizeof(bool) * width);
        if (matrix[i] == NULL) {
            fprintf(stderr, "Could not allocate bool row.\n");
            exit(EXIT_FAILURE);
        }
    }

    // sets all coordinates to be false
    for (int i = 1; i < height - 1; i++) {
        for (int j = 1; j < width - 1; j++) {
            matrix[i][j] = false;
        }
    }

    return matrix;
}

void freeBoolMatrix (Wall w, bool **m) {
    for (int i = 0; i < WallHeight(w); i++) {
        free(m[i]);
    }
    free(m);
}

void freeRockMatrix (Wall w, struct rock **m) {
    for (int i = 0; i < WallHeight(w); i++) {
        free(m[i]);
    }
    free(m);
}