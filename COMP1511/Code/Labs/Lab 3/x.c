// x.c
//
// Prints a big x with the size determined by the user.
//
// z5419487 L.T.GU 2022 - 22T1 Week 3 Lab 3

#include <stdio.h>

int main (void) {
    int size = 0;

    printf("Enter size: ");
    scanf("%d", &size);

    int count = 0;
    while (count < size) {
        int position = 1;
        while (position <= size) {
            if (position == count + 1 || position == size - count) {
                printf("*");
            }
            else {
                printf("-");
            }
            position++;
        }
        printf("\n");
        count++;
    }
    return 0;
}