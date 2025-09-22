// dice_range.c 
//
// Determines range of dice and average roll based on parameters
//
// L.T. Gu 2022 - 22T1 Week 2, Lab 2

#include <stdio.h>

int main (void) {
    int sides = 0;
    int dice = 0;
    double min = 1;
    int max = 6;
    double average = 0.0;

    printf("Enter the number of sides on your dice: ");
    scanf("%d", &sides);
    printf("Enter the number of dice being rolled: ");
    scanf("%d", &dice);

    if (sides < 1 || dice < 1) {
        printf("These dice will not produce a range.\n");
    }
    else {
        min = min*dice;
        max = sides*dice;
        average = (min + max)/2;

        printf("Your dice range is %.0f to %d.\n", min, max);
        printf("The average value is %lf\n", average);
    } 

    return 0;
}