// Hotel Rooms
// hotel_rooms.c 
//
// Written 11-03-2022
// By L.T.GU (z5419487)
//
// Scans hotel rooms and prices.

#include <stdio.h>

#define MAX_ROOMS 50

struct hotel_room {
    // TODO: fill this in with the details of each hotel room
    int number;
    double price;
};

// Prints the room in the correct format when given the room_number
// and price of it.
void print_room(int room_number, double price);

int main(void) {

    int rooms;
    printf("How many rooms? ");
    scanf("%d", &rooms);

    struct hotel_room room_list[MAX_ROOMS] = {};
    printf("Enter hotel rooms:\n");
    int count = 0;
    struct hotel_room room;

    while (count < rooms) {
        scanf("%d %lf", &room.number, &room.price);
        room_list[count] = room;
        count++;
    }

    count = 0;
    printf("Room List:\n");
    while (count < rooms) {
        print_room(room_list[count].number, room_list[count].price);
        count++;
    }

    return 0;
}

// Prints the room in the correct format when given the room_number
// and price of it.
//
// Takes in:
// - `room_number` -- The hotel room's room number.
// - `price` -- How much the hotel room costs.
//
// Returns: nothing.
void print_room(int room_number, double price) {

    printf("Room %d @ $%.2lf\n", room_number, price);

    return;
}