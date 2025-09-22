// is_leap_year.c
//
// Takes a year input and determines if it is a leap year.
//
// L.T. Gu 2022 - 22T1 Week 2, Lab 2

#include <stdio.h>

int main (void) {
    
    int year = 0;

    printf("Enter year: ");
    scanf("%d", &year);

    if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0) {
        printf("%d is a leap year.\n", year);
    }
    else{
        printf("%d is not a leap year.\n", year);
    }

    return 0;
}