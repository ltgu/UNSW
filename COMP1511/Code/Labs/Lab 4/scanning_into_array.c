// Scanning into Array
// scanning_into_array.c 
//
// Written 11-03-2022
// By L.T.GU (z5419487)
//
// Scans stuff into an array

#include <stdio.h>

#define MAX_SIZE 100

// Given an integer array, iterate over the array and print the minimum and
// maximum values in the array.
void print_array_minmax(int length, int numbers[MAX_SIZE]);

int main(void) {

    int numbers[MAX_SIZE] = {};

    printf("How many numbers: ");
    int length = 0;
    scanf("%d", &length);

    printf("Please enter numbers: ");
    int count = 0;
    int number = 0;
    
    while (count < length) {
        scanf("%d", &number);
        numbers[count] = number;
        count++;
    }

    print_array_minmax(length, numbers);

    return 0;
}

//////////////////////// DO NOT CHANGE THE CODE BELOW! ////////////////////////

// Given an integer array, iterate over the array and print the minimum and
// maximum values in the array.
//
// Takes in:
// - `length` -- The length of the array.
// - `numbers[MAX_SIZE]` -- The integer array to iterate over.
//
// Returns: nothing.
void print_array_minmax(int length, int numbers[MAX_SIZE]) {
    int index = 0;
    if (length > 0) {
        int minimum = numbers[index];
        int maximum = numbers[index];

        while (index < length) {
            if (numbers[index] < minimum) {
                minimum = numbers[index];
            } else if (numbers[index] > maximum) {
                maximum = numbers[index];
            }
            
            index++;
        }

        printf("Minimum: %d\nMaximum: %d\n", minimum, maximum);
    }
    
    return;
}
