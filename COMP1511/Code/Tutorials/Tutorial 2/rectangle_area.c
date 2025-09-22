// rectangle_area.c
// Calculates area of rectangle based on 2 side input. Task for tutorial 2.
// L.T. Gu 2022 - 22T1 Week 2, Tutorial 2

#include <stdio.h>

int main (void) {
    // Define variables
    int side1 = 0;
    int side2 = 0;
    int area = 0;

    // Input side lengths
    printf("Input side length 1: ");
    scanf("%d\n", &side1);
    printf("Input side length 2: ");
    scanf("%d\n", &side2);
    
    // Check inputs are valid
    if (side1 >= 0 && side2 >= 0) {
        area = side1*side2;
        printf("Area of the rectangle is %d.\n", area);
    }
    else {
        printf("Invalid area. Please check your side inputs.");
    }

    return 0;
}