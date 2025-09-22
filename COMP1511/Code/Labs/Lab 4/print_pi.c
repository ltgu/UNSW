// Print Pi
// print_pi.c
//
// Prints the first n digits of pi, where n is specified 
// by the user
//
// z5419487 L.T.Gu 2022, Week 4 Lab 4

#include <stdio.h>

#define MAX_DIGITS 10

void print_pi(int num_digits);

int main(void) {
    // DO NOT EDIT CODE HERE!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
    printf("How many digits of pi would you like to print? ");
    int digits;
    scanf("%d", &digits);
    print_pi(digits);

    return 0;
    // DO NOT EDIT CODE HERE!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
}

void print_pi(int num_digits) {
    // DO NOT CHANGE THIS LINE
    int pi[MAX_DIGITS] = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3};
    // TODO: Finish this function below
    int digit = 0;

    while (digit < num_digits) {
        if (digit == 1) {
            printf(".");
        }
        printf("%d", pi[digit]);
        digit++;
    }
    printf("\n");
}