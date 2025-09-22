// Calculator
// cs_calculator.c 
//
// Written 11-03-2022
// By L.T.GU (z5419487)
//
// Does some calculations or something

#include <stdio.h>

int main (void) {
    char instruction;
    int number_1;
    int number_2;
    int output = 0;
    int count;
    
    printf("Enter instruction: ");
    int ret_val = scanf(" %c", &instruction);

    while (ret_val == 1) {
        output = 0;
        count = 0;

        if (instruction == 's') {
            scanf("%d", &number_1);
            output = number_1 * number_1;
        }
        else {
            count = 0;
            scanf("%d %d", &number_1, &number_2);
            output += number_1;
            while ((count < number_2 - 1) && number_2 > 0) {
                output = output * number_1;
                count++;
            }
        }

        printf("%d\n", output);
        printf("Enter instruction: ");
        ret_val = scanf(" %c", &instruction);
    }

        

    return 0;
}