// COMP1511 Remove Duplicates
// remove_duplicates_function.c

// Written 18-03-2022
// By L.T.GU (z5419487)

// Function to remove duplicates from an array

int remove_duplicates(int length, int source[length], int destination[length]) {
    int source_index = 0;
    int destination_index = 0;
    int elements = 0;
    int is_duplicate = 0;
    int working_index = 0;

    while (source_index < length) {
        is_duplicate = 0;
        working_index = 0;

        while (working_index < length && is_duplicate == 0) {
            if (source[source_index] == destination[working_index]) {
                is_duplicate = 1;
            }
            working_index++;
        }

        if (is_duplicate == 0) {
            elements++;
            destination[destination_index] = source[source_index];
            destination_index++;
        }

        source_index++;
    }

    return elements;
}