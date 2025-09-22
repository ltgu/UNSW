// addition.c
// 
// Asks for, and adds the number of tutors and students in a class.
//
// L.T. Gu 2022 - 22T1 Week 2, Lab 2

#include <stdio.h>

int main (void) {
    int students = 0;
    int tutors = 0;
    int total = 0;
    
    printf("Please enter the number of students and tutors: ");
    scanf("%d %d", &students, &tutors);

    total = students + tutors;

    printf("%d + %d = %d\n", students, tutors, total);

    return 0;
}