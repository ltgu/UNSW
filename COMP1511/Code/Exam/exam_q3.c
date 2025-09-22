// Starter code for exam_q3.

#include <stdio.h>

#define TRUE 1
#define FALSE 0

#define MAX_ARRAY 10000

int main(void) {
    int repeated = FALSE;
    int input;
    int count = 0;
    int numbers[10000] = {0};
    int return_value = scanf("%d", &input); 

    while (return_value > 0 && repeated == FALSE) {
        
        for (int i = 0; i <= count; i++) {
            if (numbers[i] == input) {
                repeated = TRUE;
            }
        }

        if (repeated == TRUE) {
            printf("%d is repeated\n", input);
        }
        else {
            numbers[count] = input;
            return_value = scanf("%d", &input);
            count++;
        }

    }


    return 0;
}
