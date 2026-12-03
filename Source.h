#ifndef SOURCE_H
#define SOURCE_H
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {int card; int sweet;}Card;
typedef struct {Card cards[5];}Hand;

typedef enum{Ace = 1, Deuce, Three, Four, Five, Six, Seven, Eight, Nine, Ten, Jack, Queen, King}cards_numbers;
typedef enum{Hearts = 1, Diamonds, Clubs, Spades}cards_faces;

#define HAND_BASE 759375

void shuffle(int wDeck[][13]);
void deal(const int wDeck[][13], Hand *player, Hand *dealer);
void draw_card(const int wDeck[][13], int *next_card, Card *card);
int are_pair(const Card player[5]);
void print_hand_rank(int score);
void replace_cards(const int wDeck[][13], Card player[5], int *next_card);
void dealer_draw(const int wDeck[][13], Card dealer[5], int *next_card);
int betting(int *player_money, int *dealer_money, int *pot);
void determine_winner(int player_rank, int dealer_rank, int *player_money, int *dealer_money, int *pot);
int read_number(const char *prompt, int min, int max);
void print_game_rules();

#endif