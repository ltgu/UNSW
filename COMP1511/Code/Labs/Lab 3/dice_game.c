// dice_game.c
//
// Dice game that totals the results of 10 dice rolls, 
// with '1' rolls being doubled.
//
// Some code borrowed from
// https://cgi.cse.unsw.edu.au/~cs1511/22T1/lab/03/questions
//
// z5419487 L.T.GU 2022 - 22T1 Week 3 Lab 3

#include <stdio.h>

// borrowed from question example
#define TRUE 1
#define FALSE 0

int main (void) {
    int last_was_1 = FALSE;
    int input = 0;
    int sum = 0;

    printf("Enter numbers: ");

    int count = 0;
    while (count < 10) {
        scanf("%d", &input);

        if (last_was_1 == TRUE) {
            sum += input * 2;
        }
        else {
            sum += input;
        }

        if (input == 1) {
            last_was_1 = TRUE;
        }
        else{
            last_was_1 = FALSE;
        }
        count++;
    }
    printf("The sum of dice rolls is %d.\n", sum);
    return 0;
}