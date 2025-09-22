// boxes.c
//
// Prints x amount of boxes stacked in each other.
// I hate this.
//
// z5419487 L.T.GU 2022 - Week 3 Lab 3

#include <stdio.h>

#define TRUE 1
#define FALSE 0

int triangle1(int row, int pos, int size);
int triangle2(int row, int pos, int size);
int triangle3(int row, int pos, int size);
int triangle4(int row, int pos, int size);

int main (void) {
    int boxes = 0;
    
    printf("How many boxes: ");
    scanf("%d", &boxes);

    int size = boxes*3 + (boxes - 1);
    int row = 0;
    int pos = 0;

    while (row < size) {
        pos = 0;
        while (pos < size) {
            if (triangle1(row, pos, size) || triangle2(row, pos, size)\
            || triangle3(row, pos, size) || triangle4(row, pos, size)) {
                printf("*");
            }
            else {
                printf("-");
            }
            pos++;
        }
        printf("\n");
        row++;
    }

}   

int triangle1 (int row, int pos, int size) {
    int is_asterisk = FALSE;
    if (row >= pos && row <= size - pos - 1 && pos % 2 == 0) {
        is_asterisk = TRUE;
    }

    return is_asterisk;
}

int triangle2 (int row, int pos, int size) {
    int is_asterisk = FALSE;
    if (row <= pos && row >= size - pos - 1 && pos % 2 == 0) {
        is_asterisk = TRUE;
    }

    return is_asterisk;
}

int triangle3 (int row, int pos, int size) {
    int is_asterisk = FALSE;
    if (pos >= row && pos <= size - row - 1 && row % 2 == 0) {
        is_asterisk = TRUE;
    }

    return is_asterisk;
}

int triangle4 (int row, int pos, int size) {
    int is_asterisk = FALSE;
    if (pos <= row && pos >= size - row - 1 && row % 2 == 0) {
        is_asterisk = TRUE;
    }

    return is_asterisk;
}