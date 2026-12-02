#include "Source.h"

void shuffle (int wDeck[][13])
{
	int row = 0;    /* row number */
	int column = 0; /*column number */
	int card = 0;   /* card counter */

	/* for each of the 52 cards, choose slot of deck randomly */
	for (card = 1; card <= 52; card++)
	{
		/* choose new random location until unoccupied slot found */
		do
		{
			row = rand () % 4;
			column = rand () % 13;
		} while (wDeck[row][column] != 0);

		/* place card number in chosen slot of deck */
		wDeck[row][column] = card;
	}
}


void deal (const int wDeck[][13], const char *wFace[], const char *wSuit[])
{
	int row = 0;    /* row number */
	int column = 0; /*column number */
	int card = 0;   /* card counter */
 
	/* deal each of the 52 cards */
	for (card = 1; card <= 52; card++)
	{
		/* loop through rows of wDeck */
		for (row = 0; row <= 3; row++)
		{
			/* loop through columns of wDeck for current row */
			for (column = 0; column <= 12; column++)
			{
				/* if slot contains current card, display card */
				if (wDeck[row][column] == card)
				{
					printf ("%5s of %-8s%c", wFace[column], wSuit[row], card % 2 == 0 ? '\n' : '\t');
				}
			}
		}
	}
}
int int are_pair(int player_cards[5], int face_down_cards[5])
{
    int count[14] = {0};
    int sweet_count[5] = {0};
    int pairs = 0;
    for(int i = 0; i < 5; i++){count[player_cards[i]]++;}
    for(int i = 0; i < 5; i++){count[face_down_cards[i]]++;}
    for(int i = 0; i < 5; i++){sweet_count[sweet_player_cards[i]]++;}
    for(int i = 0; i < 5; i++){sweet_count[sweet_face_down_cards[i]]++;}
    for(int i = 1; i <= 13; i++){if(count[i] == 2){pairs++;}}
    if(pairs == 1){printf("You Have a Pair\n");}
    if(pairs >= 2){printf("You Have a Two Pair\n");}
    for(int i = 1; i <= 13; i++){if(count[i] == 3){printf("You Have a Three-of-a-kind\n");}}
    for(int i = 1; i <= 13; i++){if(count[i] == 4){printf("You Have a Four-of-a-kind\n");}}
    for(int i = 1; i <= 13; i++){for(int j = 1; j <= 13; j++){if(i != j && count[i] >= 3 && count[j] >= 2){printf("You Have a Full House\n");}}}
    for(int i = 1; i <= 9; i++){if(count[i] >= 1 && count[i + 1] >= 1 && count[i + 2] >= 1 && count[i + 3] >= 1 && count[i + 4] >= 1){printf("You Have a Straight\n");}}
    if(count[10] >= 1 && count[11] >= 1 && count[12] >= 1 && count[13] >= 1 && count[1] >= 1){printf("You Have a Straight\n");}
    for(int i = 1; i <= 4; i++){if(sweet_count[i] >= 5){printf("You Have a Flush\n");}}
    return 0;
}