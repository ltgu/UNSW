/* 
Devowel
devowel.c

Written 01-04-2022
By L.T.Gu (z5419487)

Removes lowercase vowel from input
and then outputs

*/

#include <stdio.h>

#define TRUE 1
#define FALSE 0
#define MAX_LENGTH 100

int main (void) {

    int lower_vowel = FALSE;
    int counter = 0;
    char lower_vowels[6] = {'a', 'e', 'i', 'o', 'u', '\0'};
    char input[MAX_LENGTH];
    char output[MAX_LENGTH];

    while (fgets(input, MAX_LENGTH, stdin) != NULL) {
        
        lower_vowel = FALSE;
        int output_counter = 0;

        int i = 0;

        while (input[i] != '\0') {
            counter = 0;
            
            while (lower_vowels[counter] != '\0') {
                if (input[i] == lower_vowels[counter]) {
                    lower_vowel = TRUE;
                }

                counter++;
            } 

            if (lower_vowel == FALSE) {
                output[output_counter] = input[i];
                output_counter++;
            }

            lower_vowel = FALSE;
            i++;
        }

        output[output_counter] = '\0';
        i = 0;

        while (output[i] != '\0') {
            printf("%c", output[i]);
            i++;
        }

    }

    return 0;
}