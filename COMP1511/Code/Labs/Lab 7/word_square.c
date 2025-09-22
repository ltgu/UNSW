/* 
Word Square
word_square.c

Written 01-04-2022
By L.T.Gu (z5419487)

Makes a word square
*/

#include <stdio.h>

#define MAX_LENGTH 1024

int main (void) {

    printf("Input word: ");

    char word[MAX_LENGTH];
    int count = 0;
    
    while (fgets(word, MAX_LENGTH, stdin) != NULL) {

        printf("\nWord square is:\n");
        
        while (word[count] != '\0') {
            count++;
        }

        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count; j++) {
                printf("%c", word[j]);
            }
        }
    
    }

    return 0;
}