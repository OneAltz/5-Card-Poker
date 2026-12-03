#include "Asci.h"

/* Print each row across all five cards before starting a new row. */
static void print_hand(const player_cards hand[5], int reveal)
{
    const char *rank[] = {"", "A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
    const char *sweet[] = {"", "♥", "♦", "♣", "♠"};

    for(int i = 0; i < 5; i++){printf("+-----+ ");}
    printf("\n");
    for(int i = 0; i < 5; i++){if(reveal){printf("|%-5s| ", rank[hand[i].card]);}else{printf("|#####| ");}}
    printf("\n");
    for(int i = 0; i < 5; i++){if(reveal){printf("|  %s  | ", sweet[hand[i].sweet]);}else{printf("|# X #| ");}}
    printf("\n");
    for(int i = 0; i < 5; i++){if(reveal){printf("|%5s| ", rank[hand[i].card]);}else{printf("|#####| ");}}
    printf("\n");
    for(int i = 0; i < 5; i++){printf("+-----+ ");}
    printf("\n");
}

void print_card(const player_cards player[5])
{
    printf("\nPlayer Cards:\n");
    print_hand(player, 1);
    for(int i = 0; i < 5; i++){printf("  [%d]   ", i + 1);}
    printf("\n");
}

void print_dealer(const dealer_cards dealer[5], int reveal)
{
    printf("\nDealer Cards:\n");
    print_hand(dealer, reveal);
}
