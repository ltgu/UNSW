// CS Airline Manifest
// manifest.c
//
// This program was written by L. T. Gu. (z5419487)
// on 2022-04-22
//
// Version 1.0.0 2022-04-02: Initial Release.
//
// Contains functions for adding, deleting, merging and printing
// passenger manifest data for each airport.


#include "manifest.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct person {
    char name[MAX_NAME_LEN];
    double weight;
    struct person *next;
};

// Internal Function Prototypes
struct person *create_person(char name[MAX_NAME_LEN], double weight);

struct manifest *create_manifest() {
    struct manifest *manifest = malloc(sizeof(struct manifest));
    manifest->people = NULL;
    return manifest;
}

void print_manifest(struct manifest *manifest) {
    printf("Manifest:\n");

    if (manifest == NULL) {
        return;
    }

    // Loop through list
    struct person *curr = manifest->people;
    while (curr != NULL) {
        printf("    %03.2lf - %s\n", curr->weight, curr->name);
        curr = curr->next;
    }
}

// PROVIDED FUNCTION
// Given person info, mallocs space for the person
// Parameters:
//     name        = name of the new person
//     weight      = weight of the new person
// Returns:
//     pointer to the malloc'd person
struct person *create_person(char name[MAX_NAME_LEN], double weight) {
    // Malloc the new person
    struct person *new_person = malloc(sizeof(struct person));

    // Copy data
    strcpy(new_person->name, name);
    new_person->weight = weight;
    new_person->next = NULL;

    return new_person;
}

void add_person(struct manifest *manifest, char name[MAX_NAME_LEN],
                double weight) {
    // Create a new person
    struct person *new_person = create_person(name, weight);

    // Check if list is empty
    if (manifest->people == NULL) {
        manifest->people = new_person;
        return;
    }

    // Find the end of the list
    struct person *curr = manifest->people;
    while (curr->next != NULL) {
        curr = curr->next;
    }

    // Curr now points to the last person in the list
    // Add the new person to the end of the list
    curr->next = new_person;
}

void delete_manifest(struct manifest *manifest) {

    if (manifest == NULL) {
        return;
    }

    // Free the list of people
    struct person *curr = manifest->people;
    while (curr != NULL) {
        
        struct person *temp = curr->next;
        free(curr);
        curr = temp;
    }

    // Free the malloc
    free(manifest);
}

// Stage 4 Functions

// gets the combined weight of everyone in the manifesto
double manifest_weight(struct manifest *manifest) {

    double total_weight = 0.0;
    struct person *current = manifest->people;

    while (current != NULL) {
        total_weight += current->weight;
        current = current->next;
    }

    return total_weight;
}

// returns a new combined manifest from 2 input manifests
// delete and free the 2 input manifests
struct manifest *join_manifest(struct manifest *manifest_1, struct manifest *manifest_2) {

    struct manifest *combined_manifest = create_manifest();
    struct person *current_2 = manifest_2->people;
    struct person *current_1 = manifest_1->people;

    // iterate through both manifests and add each person to the new combined manifesto
    while (current_2 != NULL) {
        add_person(combined_manifest, current_2->name, current_2->weight);
        current_2 = current_2->next;
    }

    while (current_1 != NULL) {
        add_person(combined_manifest, current_1->name, current_1->weight);
        current_1 = current_1->next;
    }

    // delete and free old malloc'd manifests
    delete_manifest(manifest_2);
    delete_manifest(manifest_1);

    return combined_manifest;

}
