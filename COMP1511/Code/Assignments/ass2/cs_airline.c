// CS Airline
// cs_airline.c
//
// This program was written by L. T. Gu (z5419487)
// on 2022-04-20
//
// Version 1.0.0 2022-04-02: Initial Release.
// Version 1.0.1 2022-04-06: Fixed style issue with help function.
//
// An airline booking system capable of managing a single 
// flight with multiple stops

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// manifest.h for Stage 4
#include "manifest.h"

////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////  CONSTANTS  /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

// The buffer length is used for reading a single line
#define MAX_STRING_LEN 100

// Commands
#define COMMAND_PRINT_HELP "help"
#define COMMAND_PRINT_ROUTE "print"
#define COMMAND_SUBROUTE "subroute"
#define COMMAND_CHANGE_ORIGIN "change_origin"
#define COMMAND_BYPASS "bypass"
#define COMMAND_EMERGENCY "emergency"
#define COMMAND_CANCEL "cancel"
#define COMMAND_REVERSE "reverse"
#define COMMAND_ADD_PERSON "add_person"
#define COMMAND_PRINT_MANIFEST "print_manifest"
#define COMMAND_FLIGHT_STATS "stats"

// Booleans
#define TRUE 1
#define FALSE 0

// Arrival/departure error checking constants
#define VALID 1
#define DEP_ERR 0
#define NEW_DEP_ERR -1

// Mathematical constants
#define TIME_FACTOR 100
#define HOUR_FACTOR 60

// Time constants
#define MIN_HOUR 0

// Emergency constants
#define EMERGENCY_AIRPORT "ALT0"
#define EMERGENCY_DEP 0

////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////  STRUCTS  //////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

// Airports represent 'stops' along the flight path
// These are the 'nodes' of the linked list
struct airport {
    char code[MAX_STRING_LEN];
    int arrival_time;
    int departure_time;
    struct airport *next_airport;
    // stage 4 implementation
    struct manifest *manifest;
};

// Root flight structure
// This stores the state of the current flight
// (i.e. the head and tail of the linked list)
struct flight {
    struct airport *origin_airport;
    struct airport *dest_airport;
};

////////////////////////////////////////////////////////////////////////////////
/////////////////////////////  FUNCTION PROTOTYPES  ////////////////////////////
////////////////////////////////////////////////////////////////////////////////

// Helper Functions
void remove_newline(char input[MAX_STRING_LEN]);
void do_print_help(void);

void interpret_line(
    char buffer[MAX_STRING_LEN],
    int *val0,
    int *val1,
    char word[MAX_STRING_LEN]
);

// Stage 1 Functions
struct flight *setup_flight(void);
void do_print_airports(struct flight *flight);
void print_one_airport(struct airport *ap);
struct airport *create_airport(
    char code[MAX_STRING_LEN],
    int arrival_time,
    int departure
);

// Stage 2 Functions
void do_subroute(struct flight *flight);
void do_change_origin(struct flight *flight);
void do_bypass(struct flight *flight);
void calculate_hours(int start, int end, int *hours, int *minutes);

// Stage 3 Functions
void do_emergency(struct flight *flight);
struct flight *do_cancel (struct flight *flight);
struct flight *do_reverse (struct flight *flight);

// Stage 4 Functions
void add_to_manifest(struct flight *flight);
void print_airport_manifest(struct flight *flight);
void get_flight_stats(struct flight *flight);
struct airport *get_airport (struct flight *flight, char code[MAX_STRING_LEN]);

// Universal Functions
int validate_times (int arrival, int departure, int prev_departure);
int find_airport(struct flight *flight, char code[MAX_STRING_LEN]); 
void remove_airports (struct airport *aiport);

////////////////////////////////////////////////////////////////////////////////
//////////////////////////  FUNCTION IMPLEMENTATIONS  //////////////////////////
////////////////////////////////////////////////////////////////////////////////

int main(void) {

    // Stage 1.1
    struct flight *flight = setup_flight();

    printf("Enter Command: ");
    char command_line[MAX_STRING_LEN];
    while (fgets(command_line, MAX_STRING_LEN, stdin) != NULL) {

        remove_newline(command_line);

        // commands to parse
        if (strcmp(COMMAND_PRINT_HELP, command_line) == 0) {
            do_print_help();
        } else if (strcmp(COMMAND_PRINT_ROUTE, command_line) == 0) {
            do_print_airports(flight);
        } else if (strcmp(COMMAND_SUBROUTE, command_line) == 0) {
            do_subroute(flight);
        } else if (strcmp(COMMAND_CHANGE_ORIGIN, command_line) == 0) {
            do_change_origin(flight);
        } else if (strcmp(COMMAND_BYPASS, command_line) == 0) {
            do_bypass(flight);
        } else if (strcmp(COMMAND_EMERGENCY, command_line) == 0) {
            do_emergency(flight);
        } else if (strcmp(COMMAND_CANCEL, command_line) == 0) {
            flight = do_cancel(flight);
        } else if (strcmp(COMMAND_REVERSE, command_line) == 0) {
            flight = do_reverse(flight);
        } else if (strcmp(COMMAND_ADD_PERSON, command_line) == 0) {
            add_to_manifest(flight);
        } else if (strcmp(COMMAND_PRINT_MANIFEST, command_line) == 0) {
            print_airport_manifest(flight);
        } else if (strcmp(COMMAND_FLIGHT_STATS, command_line) == 0) {
            get_flight_stats(flight);
        }
            
        printf("Enter Command: ");
    }

    printf("Goodbye!\n");

    // Stage 3 and 4, freeing up malloc'd memory on exit
    remove_airports(flight->origin_airport);
    delete_manifest(flight->origin_airport->manifest);
    free(flight->origin_airport);
    free(flight);

    return 0;
}

// Stage 1.1
// Creates and initialises a flight by asking the user for input.
// Parameters:
//     None
// Returns:
//     Pointer to the malloc'd flight
struct flight *setup_flight(void) {
    // Create a new, empty flight
    struct flight *new_flight = malloc(sizeof(struct flight));
    new_flight->origin_airport = NULL;
    new_flight->dest_airport = NULL;

    // Read number of stops using fgets
    printf("How many stops will be enroute? ");
    char input_line[MAX_STRING_LEN] = {0};
    fgets(input_line, MAX_STRING_LEN, stdin);
    // Convert the string to a number
    int num_stops = 0;
    num_stops = atoi(input_line);
    
    int prev_departure = MIN_HOUR;
    int arrival = MIN_HOUR;
    int departure = MIN_HOUR;
    char code[MAX_STRING_LEN] = {0};
    struct airport *new_airport = NULL;

    // Read in stops until the specified amount
    for (int i = 0; i < num_stops; i++) {
        fgets(input_line, MAX_STRING_LEN, stdin);
        interpret_line(input_line, &arrival, &departure, code);
        // Validate and create airports
        if (validate_times(arrival, departure, prev_departure) == VALID 
        && new_airport == NULL) {
            new_airport = create_airport(code, arrival, departure);
            prev_departure = departure;
        }
        else if (validate_times(arrival, departure, prev_departure) == VALID) {
            new_airport->next_airport = create_airport(code, arrival, departure);
            new_airport = new_airport->next_airport;
            prev_departure = departure;
        }
        else if (validate_times(arrival, departure, prev_departure) == DEP_ERR) {
            printf("Departure time cannot be before the arrival time!\n");
        }
        else {
            printf("New arrival time cannot be before the previous departure time\n");
        }
        // Assign origin and destination airports to flight
        if (i == 0) {
            new_flight->origin_airport = new_airport;
        }
        else if (i == num_stops - 1) {
            new_flight->dest_airport = new_airport;
        }
    }
    return new_flight;
}

// Stage 1.2
// Given a pointer to a flight struct, prints all the info about the route
// Parameters:
//     flight = the flight which contains the flight route to print
// Returns:
//     None
void do_print_airports(struct flight *flight) {

    struct airport *current = flight->origin_airport;

    printf("ROUTE:\n");

    while (current != NULL) {
        print_one_airport(current);
        current = current->next_airport;
    }

}

// Stage 1.2
// PROVIDED FUNCTION - DO NOT CHANGE
// Given a pointer to an airport struct,
// prints all the info about the airport
// Parameters:
//     ap = the airport to print
// Returns:
//     None
void print_one_airport(struct airport *ap) {
    printf(
        "%8s:    %04d -> %04d\n",
       ap->code,
       ap->arrival_time,
       ap->departure_time
    );
}

// Stage 1.1
// Given the information about a new airport,
// Uses `malloc` to create memory for it and returns a pointer to
// that memory.
// Parameters:
//     code            = the airport ICAO code
//     arrival_time    = the arrival time of the new airport
//     departure_time  = the departure time of the new airport
// Returns:
//     A pointer to the malloc'd struct airport
struct airport *create_airport(
    char code[MAX_STRING_LEN],
    int arrival_time,
    int departure_time)
{
    // Malloc new struct
    struct airport *new_airport = malloc(sizeof(struct airport));

    // initialise airport fields
    strcpy(new_airport->code, code);
    new_airport->arrival_time = arrival_time;
    new_airport->departure_time = departure_time;
    new_airport->next_airport = NULL;

    // stage 4 implementation of passenger manifests
    new_airport->manifest = create_manifest();

    return new_airport;
}

// get subroute time of flight between origin and specified airport
void do_subroute(struct flight *flight) {
    
    char code[MAX_STRING_LEN] = {};
    printf("Enter airport code: ");

    // scans in code using fgets and strtok removes \n and \0
    fgets(code, MAX_STRING_LEN, stdin);
    strtok(code, "\n");

    struct airport *current = flight->origin_airport;
    current = flight->origin_airport;

    if (find_airport(flight, code) == TRUE) {
        int start_hour = current->departure_time;
        int end_hour = MIN_HOUR;

        int hours;
        int minutes;

        // set end time to arrival time at specified airport
        while (strcmp(code, current->code) != 0) {
            if (strcmp(code, current->next_airport->code) == 0) {
                end_hour = current->next_airport->arrival_time;
            }
            current = current->next_airport;
        }

        calculate_hours(start_hour, end_hour, &hours, &minutes);

        printf("Time for subroute: %d hrs & %d mins\n", hours, minutes);
    }

    else {
        printf("Desired subroute destination does not exist!\n");
    }

    return;
}

// calculates the time difference between 24 hour time to x hours and y minutes
void calculate_hours (int start, int end, int *hours, int *minutes) {
    
    // based on pseudocode given in stage 2.1 of task spec
    *hours = (end / TIME_FACTOR) - (start / TIME_FACTOR);
    *minutes = (end % TIME_FACTOR) - (start % TIME_FACTOR);

    int minute_diff = *hours * HOUR_FACTOR + *minutes;

    if (minute_diff < 0) {
        minute_diff *= -1;
    }

    *hours = minute_diff / HOUR_FACTOR;
    *minutes = minute_diff % HOUR_FACTOR;

    return;
}

// validate arrival and departure times
int validate_times (int arrival, int departure, int prev_departure) {
    if (arrival <= departure && arrival >= prev_departure) {
        return VALID;
    }
    else if (arrival > departure) {
        return DEP_ERR;
    }
    else {
        return NEW_DEP_ERR;
    }
}

// identify if airport exists in flight plan
int find_airport (struct flight *flight, char code[MAX_STRING_LEN]) {
    
    struct airport *current = flight->origin_airport;
    int contains = FALSE;

    while (current != NULL) {

        if (strcmp(code, current->code) == 0) {
            contains = TRUE;
        }

        current = current->next_airport;
    }

    if (contains == TRUE) {
        return TRUE;
    }
    else {
        return FALSE;
    }

}

// change origin airport by appending new airport to head of linked list
// and updating origin airport in struct flight
void do_change_origin(struct flight *flight) {

    printf("Enter new origin info: ");

    char input_line[MAX_STRING_LEN] = {0};
    fgets(input_line, MAX_STRING_LEN, stdin);

    int arrival = MIN_HOUR;
    int departure = MIN_HOUR;
    char code[MAX_STRING_LEN] = {0};
    interpret_line(input_line, &arrival, &departure, code);

    if (find_airport(flight, code) == TRUE) {
        printf("New airport code is not unique!\n");
    }
    else {
        struct airport *current = flight->origin_airport;

        //unfortunately different logic to validate_times
        // due to previous departure instead of previous arrival comparison
        if (arrival <= departure && current->departure_time >= arrival) {
            struct airport *new_origin = create_airport(code, arrival, departure);
            new_origin->next_airport = current;
            flight->origin_airport = new_origin;
            printf("Added: %s\n", code);
        }

        else if (current->departure_time >= arrival) {
            printf("Departure time cannot be before the arrival time!");
        }

        else {
            printf("Departure of new origin cannot be after the \
            arrival time of the next airport!");
        }
    }

    return;
}

// bypass airport if it exists in flight plan
void do_bypass (struct flight *flight) {

    printf("Enter airport code: ");
    char code[MAX_STRING_LEN] = {0};

    // scans in code using fgets and strtok removes \n and \0
    fgets(code, MAX_STRING_LEN, stdin);
    strtok(code, "\n");

    if (find_airport(flight, code) == TRUE) {
        struct airport *previous = NULL;
        struct airport *current = flight->origin_airport;
        
        int done = FALSE;
        
        while (current != NULL && done == FALSE) {
            if (strcmp(code, current->code) == 0 && previous != NULL) {
                previous->next_airport = current->next_airport;
                free(current);
                done = TRUE;
            }
            else if (strcmp(code, current->code) == 0 && current->next_airport != NULL) {
                flight->origin_airport = current->next_airport;
                free(current);
                done = TRUE;
            }
            else if (strcmp(code, current->code) == 0) {
                flight->origin_airport = NULL;
                free(current);
                done = TRUE;
            }
            else {
                previous = current;
                current = current->next_airport;
            }
        }
    }
    else {
        printf("No airport of that code exists!\n");
    }

    return;
}

// commit an emergency
// changes destination airport to specified emergency airport
// at the emergency time x hours after departure from origin
// and removes every subsequent airport in the flight plan
void do_emergency (struct flight *flight) {
    
    printf("How long until emergency: ");

    char input_line[MAX_STRING_LEN] = {0};
    fgets(input_line, MAX_STRING_LEN, stdin);

    // Convert the string to a number
    int hours = MIN_HOUR;
    hours = atoi(input_line);

    if (hours == MIN_HOUR) {
        remove_airports(flight->origin_airport);
        flight->origin_airport->departure_time = MIN_HOUR;
        flight->dest_airport = flight->origin_airport;
    }
    else {
        struct airport *current = flight->origin_airport;

        int had_emergency = FALSE;
        int emergency_time = current->departure_time + (hours * TIME_FACTOR);

        while (current->next_airport != NULL && had_emergency == FALSE) {
            if (current->next_airport->arrival_time >= emergency_time) {
                remove_airports(current);
                current->next_airport = create_airport(EMERGENCY_AIRPORT, 
                emergency_time, EMERGENCY_DEP);
                had_emergency = TRUE;
            }
            else {
                current = current->next_airport;
            }
        }

        if (had_emergency == FALSE) {
            printf("Flight was safe!\n");
        }

    }

    return;
}

// cancel flight and prompt to setup new flight
// deletes all airports and flights and frees malloc'd memory
struct flight *do_cancel (struct flight *flight) {

    remove_airports(flight->origin_airport);
    delete_manifest(flight->origin_airport->manifest);
    free(flight->origin_airport);
    free(flight);

    printf("Flight cancelled. Now accepting a new flight:\n");
    
    flight = setup_flight();

    return flight;
}

// reverses the flight by reversing the linked list of airports
struct flight *do_reverse (struct flight *flight) {

    struct airport *current = flight->origin_airport;
    struct airport *next = NULL;
    struct airport *previous = NULL;

    while (current != NULL) {
        next = current->next_airport;
        current->next_airport = previous;
        previous = current;
        current = next;
    }

    flight->dest_airport = flight->origin_airport;
    flight->origin_airport = previous;

    return flight;
}

// remove the airports after the specified airport
void remove_airports (struct airport *airport) {

    struct airport *current = airport->next_airport;
    struct airport *next = NULL;

    while (current != NULL) {
        next = current->next_airport;
        delete_manifest(current->manifest);
        free(current);
        current = next;
    }

    airport->next_airport = NULL;

    return;
}

// add person to manifest for airport
void add_to_manifest(struct flight *flight) {

    // scans in airport code using fgets and strtok removes \n and \0
    printf("Enter the airport code: ");
    char code[MAX_STRING_LEN] = {0};
    fgets(code, MAX_STRING_LEN, stdin);
    strtok(code, "\n");

    // scans in passenger name using fgets and strtok removes \n and \0
    printf("Enter the passenger name: ");
    char name[MAX_STRING_LEN] = {0};
    fgets(name, MAX_STRING_LEN, stdin);
    strtok(name, "\n");

    // scans in passenger weight and converts from string to double
    printf("Enter the passenger weight: ");
    char weight_str[MAX_STRING_LEN] = {0};
    fgets(weight_str, MAX_STRING_LEN, stdin);
    double weight = MIN_HOUR;
    weight = atof(weight_str);

    struct airport *airport = get_airport(flight, code);

    add_person(airport->manifest, name, weight);

    return;
}

// prints manifest for specified airport
void print_airport_manifest(struct flight *flight) {

    // scans in airport code using fgets and strtok removes \n and \0
    printf("Enter the airport code: ");
    char code[MAX_STRING_LEN] = {0};
    fgets(code, MAX_STRING_LEN, stdin);
    strtok(code, "\n");

    // check if requested airport code exists
    if (find_airport(flight, code) == TRUE) {
        print_manifest(get_airport(flight, code)->manifest);
    }
    else {
        printf("No airport of that code exists!\n");
    }

}

// finds an airport in a linked list and returns that pointer
struct airport *get_airport (struct flight *flight, char code[MAX_STRING_LEN]) {

    struct airport *current = flight->origin_airport;
    int found = FALSE;

    while (current != NULL && found == FALSE) {

        if (strcmp(code, current->code) == 0) {
            found = TRUE;
        }
        else {
            current = current->next_airport;
        }

    }

    return current;

}

// combine manifests and print flight stats
// in all airports having empty manifests except
// for the destination airport, which will have
// the combined manifest
void get_flight_stats(struct flight *flight) {

    struct airport *current = flight->origin_airport;
    struct manifest *combined = NULL;

    while (current->next_airport != NULL) {
        combined = join_manifest(current->manifest, current->next_airport->manifest);
        current->manifest = NULL;
        current->next_airport->manifest = combined;
        current = current->next_airport;
    }

    flight->dest_airport->manifest = combined;

    printf("Final manifest:\n");
    print_manifest(combined);
    printf("Total weight: %lf\n", manifest_weight(combined));

}


////////////////////////////////////////////////////////////////////////////////
//////////////////////////////  HELPER FUNCTIONS  //////////////////////////////
////////////////////////////////////////////////////////////////////////////////

// Helper Function
// You likely do not need to change this function.
//
// Given a raw string will remove and first newline it sees.
// The newline character wil be replaced with a null terminator ('\0')
// Parameters:
//     flight  = the flight to move people along of
// Returns:
//     None
void remove_newline(char input[MAX_STRING_LEN]) {

    // Find the newline or end of string
    int index = 0;
    while (input[index] != '\n' && input[index] != '\0') {
        index++;
    }
    // Goto the last position in the array and replace with '\0'
    // Note: will have no effect if already at null terminator
    input[index] = '\0';
}


// Helper Function
// You DO NOT NEED TO UNDERSTAND THIS FUNCTION, and will not need to change it.
//
// Given a raw string in the following foramt: [integer0] [integer1] [string]
// This function will extract the relevant values into the given pointer variables.
// The function will also remove any newline characters.
//
// For example, if given: "0135 0545 YSSY"
// The function will put the integer values
//     135 into the val1 pointer
//     545 into the val2 pointer
// And will copy a null terminated string
//     "YSSY" into the 'word' array
//
// If you are interested, `strtok` is a function which takes a string,
// and splits it up into before and after a "token" (the second argument)
//
// Parameters:
//     buffer  = A null terminated string in the following format
//               [integer0] [integer1] [string]
//     val0    = A pointer to where [integer0] should be stored
//     val1    = A pointer to where [integer1] should be stored
//     word    = An array for the [string] to be copied into
// Returns:
//     None
void interpret_line(
    char buffer[MAX_STRING_LEN],
    int *val0,
    int *val1,
    char word[MAX_STRING_LEN]
) {

    // Remove extra newline
    remove_newline(buffer);

    // Extract value 1 as int
    char *val0_str = strtok(buffer, " ");
    if (val0_str != NULL) {
        *val0 = atoi(val0_str);
    } else {
        *val0 = -1;
    }

    // Extract value 2 as int
    char *val1_str = strtok(NULL, " ");
    if (val1_str != NULL) {
        *val1 = atoi(val1_str);
    } else {
        *val1 = -1;
    }

    char *word_str = strtok(NULL, " ");
    if (word_str != NULL) {
        // Extract word
        strcpy(word, word_str);
    }

    if (val0_str == NULL || val1_str == NULL || word_str == NULL) {
        // If any of these are null, there were not enough words.
        printf("Could not properly interpret line: %s.\n", buffer);
    }

}

void do_print_help(void) {
    printf("+-----------------+-------------------------------------------+\n");
    printf("|Command Name     | How to Use                                |\n");
    printf("+=================+===========================================+\n");
    printf("|PRINT ROUTE      | Enter command: print                      |\n");
    printf("+-----------------+-------------------------------------------+\n");
    printf("|SUBROUTE         | Enter command: subroute                   |\n");
    printf("|                 | Enter airport code: [AIRPORT CODE]        |\n");
    printf("+-----------------+-------------------------------------------+\n");
    printf("|CHANGE ORIGIN    | Enter command: change_origin              |\n");
    printf("|                 | Enter new origin info: [ARRIVAL TIME]...  |\n");
    printf("|                 |     ... [DEPARTURE TIME] [AIRPORT CODE]   |\n");
    printf("+-----------------+-------------------------------------------+\n");
    printf("|BYPASS           | Enter command: bypass                     |\n");
    printf("|                 | Enter airport code: [AIRPORT CODE]        |\n");
    printf("+-----------------+-------------------------------------------+\n");
    printf("|EMERGENCY        | Enter command: emergency                  |\n");
    printf("|                 | How long until emergency: [TIME IN HOURS] |\n");
    printf("+-----------------+-------------------------------------------+\n");
    printf("|CANCEL           | Enter command: cancel                     |\n");
    printf("+-----------------+-------------------------------------------+\n");
    printf("|REVERSE          | Enter command: reverse                    |\n");
    printf("+-----------------+-------------------------------------------+\n");
    printf("|                 | Enter command: add_person                 |\n");
    printf("|ADD PERSON       | Enter the airport code: [AIRPORT CODE]    |\n");
    printf("|                 | Enter the passenger name: [NAME]          |\n");
    printf("|                 | Enter the passenger weight: [WEIGHT]      |\n");
    printf("+-----------------+-------------------------------------------+\n");
    printf("|PRINT MANIFEST   | Enter command: print_manifest             |\n");
    printf("|                 | Enter the airport code: [AIRPORT CODE]    |\n");
    printf("+-----------------+-------------------------------------------+\n");
    printf("|FLIGHT STATISTICS| Enter command: stats                      |\n");
    printf("+-----------------+-------------------------------------------+\n");
}
