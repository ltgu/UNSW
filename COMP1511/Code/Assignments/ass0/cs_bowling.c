// CS Bowling
// cs_bowling.c
//
// This program was written by Louie Gu (z5419487)
// on 05-03-2022
//
// Simple C program to calculate bowling scores based on
// user input of individual frames.

#include <stdio.h>

// Define key values values
#define STRIKE 10
#define TRUE 1
#define FALSE 0

int main (void) {
    int frame = 1;
    int score = 0;
    int strike_bonus = FALSE;
    int spare_bonus = FALSE;
    int bonus_bowl = FALSE;
    
    printf("Welcome to CS Bowling!\n");

    while (frame <= 10 || bonus_bowl) {
        int bowl = 1;
        int frame_score = 0;
        int is_strike = FALSE;
        
        while ((bowl <= 2 && !is_strike) || bonus_bowl) {
            int input = 0;

            // get input but differentiate from bonus strike
            if (bonus_bowl) {
                printf("Bonus Bowl 1: ");
                scanf("%d", &input);
            }
            else {
                printf("Frame %d, Bowl %d: ", frame, bowl);
                scanf("%d", &input);
            }

            // validate inputs
            if (input > 10 || input < 0 || (frame_score + input) > 10) {
                if (bonus_bowl) {
                    printf("Bonus Bowl Invalid!\n");
                }
                else {
                    printf("Bowl %d invalid!\n", bowl);
                }
            }
            else {
                // check if input was a strike
                if (input == 10) {
                    is_strike = TRUE;
                }

                // score calculations
                if (spare_bonus || strike_bonus) {
                    score += input*2;
                }
                else {
                    score += input;
                }

                frame_score += input;
            }

            // remove bonuses when counted
            if (bowl == 2) {
                strike_bonus = FALSE;
            }

            spare_bonus = FALSE;

            // add an extra bowl if bonus to exit out early
            if (bonus_bowl) {
                bowl++;
                bonus_bowl = FALSE;
            }

            bowl++;
        }

        // if not bonus bowl
        if (frame <= 10) {
            printf("Score for Frame: %d\n", frame_score);

            if (is_strike) {
                strike_bonus = TRUE;
                printf("Strike! Bonus for this frame is next two rolls.\n");
            }
            else if (frame_score == 10) {
                spare_bonus = TRUE;
                printf("Spare! Bonus for this frame is next roll.\n");
            }

            // give bonus bowl if strike or spare on frame 10
            if (frame == 10 && (strike_bonus || spare_bonus)) {
                bonus_bowl = TRUE;
            }
            else {
                bonus_bowl = FALSE;
            }
        }

        frame++;
    }

    printf("Total Score: %d\n", score);
}