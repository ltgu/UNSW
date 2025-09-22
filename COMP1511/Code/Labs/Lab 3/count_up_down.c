// count_up_down.c
//
// Reads an integer n and prints all integers up/down to n on separate lines
//
// L.Gu 2022 - 22T1 Week 3, Lab 3

#include <stdio.h>

int main (void) {
    int number = 0;
    int count = 0;

    printf("Enter number: ");
    scanf("%d", &number);

    if (number > 0) {
        while (count <= number) {
            printf("%d\n", count);
            count++;
        }
    }
    else {
        while (count >= number) {
            printf("%d\n", count);
            count--;
        }
    }

    return 0;
}