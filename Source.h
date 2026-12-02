#ifndef SOURCE_H
#define SOURCE_H
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
typedef struct {int card; int sweet;}player_cards;
typedef struct {int card; int sweet;}face_down_cards;
typedef enum{Ace = 1, Deuce = 2, Three = 3, Four = 4, Five = 5, Six = 6, Seven = 7, Eight = 8, Nine = 9, Ten = 10, Jack = 11, Queen = 12, King = 13}cards_numbers;
typedef enum{Hearts = 1, Diamonds = 2, Clubs = 3, Spades = 4}cards_faces;
void shuffle (int wDeck[][13]);
void deal(int deck, player_cards, face_down_cards);
int are_pair(int player_cards[5], int face_down_cards[5]);
#endif