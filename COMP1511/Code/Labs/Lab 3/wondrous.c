// wondrous.c
//
// Prints out the wondrous numbers of an integer.
//
// z5419487 L.T.GU 2022 - 22T1 Week 3 Lab 3

#include <stdio.h>

int main (void) {
    int number = 0;
    int count = 0;

    printf("What number would you like to see: ");
    scanf("%d", &number);

    while (number != 1) {
        count = 0;
        while (count < number) {
            printf("*");
            count++;
        }
        if (number % 2 == 0) {
            number = number/2;
        }
        else {
            number = 3*number + 1;
        }
        printf("\n");
    }

    return 0;
}