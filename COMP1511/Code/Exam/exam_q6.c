#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>

#define MAX_LEN 4096

struct card {
    int num;
    struct card *next;
};

struct card *deck_read(int player_num);
void print_deck(struct card *deck);
void place_on_pile(struct card *player, struct card *pile);
int check_win(struct card *pile);

int main(void) {
    struct card *player1 = deck_read(1);
    struct card *player2 = deck_read(2);
    struct card *pile = NULL;

    int snap = 0;
    int game_over = 0;
    int winner = 0;

    while (snap == 0 && game_over == 0) {
        
        place_on_pile(player1, pile);

        if (check_win(pile) == 1) {
            winner = 1;
            snap = 1;
            game_over = 1;
        }
        else if (player1 == NULL && player2 != NULL) {
            winner = 2;
            game_over = 1;
        }

        if (game_over == 0) {
            place_on_pile(player2, pile);

            if (check_win(pile) == 1) {
            winner = 2;
            snap = 1;
            game_over = 1;
            }
            else if (player2 == NULL && player1 != NULL) {
                winner = 1;
                game_over = 1;
            }
        }

    }

    return 0;
}

void print_deck(struct card *deck) {
    while (deck != NULL) {
        printf("%d -> ", deck->num);
        deck = deck->next;
    }
    printf("X\n");
}

// Function to create a deck for the specified player.
// Returns a pointer to the top card in the deck.
struct card *deck_read(int player_num) {
    int num;
    printf("Enter Player %d's deck values:\n", player_num);
    struct card *head = NULL;
    struct card *tail = NULL;
    while (scanf("%d", &num) == 1) {
        if (num == -1) break;
        struct card *new_card = malloc(sizeof(struct card));
        new_card->num = num;
        new_card->next = NULL;
        if (head == NULL) {
            head = tail = new_card;
        } else {
            tail = tail->next = new_card;
        }
    }
    return head;
}

void place_on_pile(struct card *player, struct card *pile) {

    struct card *current = player;
    struct card *card = NULL;

    if (current == NULL) {
        return;
    }
    else if (current->next == NULL) {
        card = current;
        player = NULL;
    }
    else {
        card = current;
        player = current->next;
    }

    card->next = NULL;

    if (pile == NULL) {
        pile = card;
    } else {
        card->next = pile;
        pile = card;
    }

    return;
}

int check_win(struct card *pile) {

    if (pile == NULL) {
        return 0;
    }
    else if (pile->next == NULL) {
        return 0;
    }
    else if (pile->num == pile->next->num) {
        return 1;
    }
    else {
        return 0;
    }


}
