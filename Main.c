#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "Source.h"
#include "Asci.h"
int main (void)
{
	const char *suit[4] = {"Hearts", "Diamonds", "Clubs", "Spades"};
	const char *face[13] = {"Ace", "Deuce", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten", "Jack", "Queen", "King"};

	/* initialize deck array */
	int deck[4][13] = {0};

	int player_cards[5] = {0};
	int face_down_cards[5] = {0};
	int sweet_player_cards[5] = {0};
	int sweet_face_down_cards[5] = {0};

	srand ((unsigned) time (NULL)); /* seed random-number generator */

	shuffle (deck);
	deal (deck, player_cards, face_down_cards, sweet_player_cards, sweet_face_down_cards);

	print_card(player_cards, face_down_cards, sweet_player_cards, sweet_face_down_cards);

	are_pair(player_cards, face_down_cards, sweet_player_cards, sweet_face_down_cards);

	return 0;
}