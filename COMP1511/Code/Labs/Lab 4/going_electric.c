// Going Electric
// going_electric.c 
//
// Written 11-03-2022
// By L.T.GU (z5419487)
//
// Determines if an electric car can make a journey.

#include <stdio.h>

#define MAX_STATIONS 10000
#define TRUE 1
#define FALSE 0

int main (void) {
    int return_value;
    int stations[MAX_STATIONS] = {};
    int input = 0;
    int count = 0;
    int charge = 0;
    int journey = 1;
    int stops = 1;
    int back_count = 0;
    int largest_charge = 0;
    int largest_count = 0;
    int failed = FALSE;
    int last_charge = 0;

    return_value = scanf("%d", &input);

    while (return_value == 1) {
        stations[count] = input;
        return_value = scanf("%d", &input);
        count++;
    }

    if (stations[0] == 0) {
        failed = TRUE;
    }

    charge += stations[0];
    charge--;
    while (journey < count) {

        if (charge == 0 && journey < count - 2) {
            back_count = last_charge + 1;
            largest_charge = 0;
            largest_count = 0;
            while (back_count <= journey) {
                if (stations[back_count] > largest_charge) {
                    largest_charge = stations[back_count];
                    largest_count = back_count;
                    last_charge = largest_count;
                }
                back_count++;
            }
            charge += largest_count - (journey - back_count + 1);
            if (charge > 0) {
                stops += 1;
            }
        }
        // else if (stations[journey - 1] > 0 && journey < count - 2) {
        //     last_charge = journey - 1;
        //     charge += stations[journey - 1];
        //     stops += 1;
        // }
        else if (charge < 0) {
            failed = TRUE;
        }

        charge--;
        journey++;
    }

    if (!failed) {
        printf("%d\n", stops);
    }
    else {
        printf("0\n");
    }

    return 0;
}