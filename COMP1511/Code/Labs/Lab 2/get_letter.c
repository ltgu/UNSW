// get_letter.c
//
// Prints out a letter given its number in the alphabet.
//
// L.T. Gu 2022 - 22T1 Week 2, Lab 2

#include <stdio.h>

int main (void) {
    // Define variables
    char uppercase = ' ';
    int index = 0;
    char ascii = ' '; 

    // Get inputs
    printf("Uppercase: ");
    scanf("%c", &uppercase);

    // Check if uppercase is valid char
    if (uppercase == 'y' || uppercase == 'n') {
        printf("Index: ");
        scanf("%d", &index);

        // Check if index is valud
        if (index > 0 && index <= 26){
            if (uppercase == 'y') {
                ascii = 64 + index;
            }
            else {
                ascii = 96 + index;
            }
            printf("The letter is %c\n", ascii);
        }
        else{
            printf("You need to enter a number between 1 and 26 inclusive\n");
            printf("Exiting the program with error code 2\n");
        }
    }
    else{
        printf("You need to enter 'y' or 'n'\n");
        printf("Exiting the program with error code 1\n");
    }

    return 0;
}