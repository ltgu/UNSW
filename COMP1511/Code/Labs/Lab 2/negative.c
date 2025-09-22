// negative.c
// 
// Determines if an input is negative and displays a message accordingly
//
// L.T. Gu 2022 - 22T1 Week 2, Lab 2

#include <stdio.h>

int main (void) {
    int number = 0;
    scanf("%d", &number);
    if (number > 0) {
        printf("You have entered a positive number.\n");
    }
    else if (number < 0) {
        printf("Don't be so negative!\n");
    }
    else {
        printf("You have entered zero.\n");
    }
    return 0;
}