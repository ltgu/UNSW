// Reverse Array
// reverse_array.c 
//
// Written 11-03-2022
// By L.T.GU (z5419487)
//
// Puts inputs into an array and then reverses them.

#include <stdio.h>

#define MAX_INPUTS 100

int main (void) {
    int return_value;
    int numbers[MAX_INPUTS] = {};
    int input = 0;
    int count = 0;
    int reverse_index = 0;

    printf("Enter numbers forwards:\n");
    return_value = scanf("%d", &input);

    while (return_value == 1) {
        numbers[count] = input;
        count++;
        return_value = scanf("%d", &input);
    }

    int numbers_reversed[MAX_INPUTS] = {};
    
    printf("Reversed:\n");
    count--;
    while (count >= 0) {
        numbers_reversed[reverse_index] = numbers[count];
        printf("%d\n", numbers_reversed[reverse_index]);
        reverse_index++;
        count--;
    }

    return 0;
}