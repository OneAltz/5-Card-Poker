#include "Source.h"
#include <errno.h>
#include <ctype.h>

void shuffle(int wDeck[][13])
{
    int row = 0;
    int column = 0;
    for(int card = 1; card <= 52; card++)
    {
        do
        {
            row = rand() % 4;
            column = rand() % 13;
        } while(wDeck[row][column] != 0);
        wDeck[row][column] = card;
    }
}

void draw_card(const int wDeck[][13], int *next_card, Card *card)
{
    for(int row = 0; row < 4; row++)
    {
        for(int column = 0; column < 13; column++)
        {
            if(wDeck[row][column] == *next_card)
            {
                card->card = column + 1;
                card->sweet = row + 1;
                (*next_card)++;
                return;
            }
        }
    }
}

void deal(const int wDeck[][13], Hand *player, Hand *dealer)
{
    int next_card = 1;

    for(int i = 0; i < 5; i++)
    {
        draw_card(wDeck, &next_card, &player->cards[i]);
        draw_card(wDeck, &next_card, &dealer->cards[i]);
    }
}
/* Ace is worth 14 when comparing cards. */
static int value(int card)
{
    if(card == Ace){return 14;}
    return card;
}

/* Return a score that includes the hand rank and tie-breaking cards. */
int are_pair(const Card player[5])
{
    int count[15] = {0};
    int sweet_count[5] = {0};
    int pairs = 0, three = 0, four = 0, straight = 0, flush = 0;
    int rank = 0;
    int score = 0;

    for(int i = 0; i < 5; i++)
    {
        count[value(player[i].card)]++;
        sweet_count[player[i].sweet]++;
    }
    for(int i = 2; i <= 14; i++)
    {
        if(count[i] == 2){pairs++;}
        if(count[i] == 3){three = 1;}
        if(count[i] == 4){four = 1;}
    }
    for(int i = 1; i <= 4; i++){if(sweet_count[i] == 5){flush = 1;}}
    for(int i = 2; i <= 10; i++)
    {
        if(count[i] && count[i+1] && count[i+2] && count[i+3] && count[i+4]){straight = i + 4;}
    }
    if(count[14] && count[2] && count[3] && count[4] && count[5]){straight = 5;}

    if(flush && straight == 14){rank = 9;}
    else if(flush && straight){rank = 8;}
    else if(four){rank = 7;}
    else if(three && pairs){rank = 6;}
    else if(flush){rank = 5;}
    else if(straight){rank = 4;}
    else if(three){rank = 3;}
    else if(pairs == 2){rank = 2;}
    else if(pairs == 1){rank = 1;}

    /* Compare straights by their highest card, including Ace-low straights. */
    if(straight){return rank * HAND_BASE + straight;}

    /* Compare matching groups first, then remaining cards, highest to lowest. */
    for(int group = 4; group >= 1; group--)
    {
        for(int i = 14; i >= 2; i--)
        {
            if(count[i] == group)
            {
                for(int j = 0; j < group; j++){score = score * 15 + i;}
            }
        }
    }
    return rank * HAND_BASE + score;
}

void print_hand_rank(int score)
{
    const char *hands[] = {"High Card", "One Pair", "Two Pair", "Three-of-a-Kind", "Straight", "Flush", "Full House", "Four-of-a-Kind", "Straight Flush", "Royal Flush"};
    printf("Hand: %s\n", hands[score / HAND_BASE]);
}

/* Read a number in a range. Return min - 1 on end of input. */
int read_number(const char *prompt, int min, int max)
{
    char line[100];
    char *end;
    while(1)
    {
        printf("%s", prompt);
        if(fgets(line, sizeof(line), stdin) == NULL){return min - 1;}
        errno = 0;
        long number = strtol(line, &end, 10);
        if(end != line && errno == 0)
        {
            while(isspace((unsigned char)*end)){end++;}
            if(*end == '\0' && number >= min && number <= max){return (int)number;}
        }
        printf("Enter a number from %d to %d.\n", min, max);
    }
}

void replace_cards(const int wDeck[][13], Card player[5], int *next_card)
{
    int selected[5] = {0};
    int replaced = 0;
    while(replaced < 3)
    {
        int choice = read_number("Choose card 1-5 to replace (0 = done): ", 0, 5);
        if(choice <= 0){break;}
        if(selected[choice - 1]){printf("Already selected.\n");continue;}
        selected[choice - 1] = 1;
        replaced++;
    }
    for(int i = 0; i < 5; i++){if(selected[i]){draw_card(wDeck, next_card, &player[i]);}}
    printf("You replaced %d card(s).\n", replaced);
}

void dealer_draw(const int wDeck[][13], Card dealer[5], int *next_card)
{
    int rank = are_pair(dealer) / HAND_BASE;
    int count[15] = {0};
    int keep[5] = {0};
    int replaced = 0;

    if(rank >= 4 && rank != 7){printf("Dealer keeps all cards.\n");return;}

    for(int i = 0; i < 5; i++){count[value(dealer[i].card)]++;}
    for(int i = 0; i < 5; i++){if(count[value(dealer[i].card)] >= 2){keep[i] = 1;}}

    /* With a high-card hand, keep the two highest cards. */
    if(rank == 0)
    {
        for(int j = 0; j < 2; j++)
        {
            int best = -1;
            for(int i = 0; i < 5; i++)
            {
                if(!keep[i] && (best == -1 || value(dealer[i].card) > value(dealer[best].card))){best = i;}
            }
            keep[best] = 1;
        }
    }
    for(int i = 0; i < 5; i++)
    {
        if(!keep[i] && replaced < 3)
        {
            draw_card(wDeck, next_card, &dealer[i]);
            replaced++;
        }
    }
    printf("Dealer replaced %d card(s).\n", replaced);
}

int betting(int *player_money, int *dealer_money, int *pot)
{
    int max = *player_money < *dealer_money ? *player_money : *dealer_money;
    printf("\nPlayer: $%d | Dealer: $%d | Pot: $%d\n", *player_money, *dealer_money, *pot);
    printf("0 = Check, -1 = Fold, Maximum bet = $%d\n", max);
    int bet = read_number("Bet: $", -1, max);
    if(bet < 0){return 0;}
    *player_money -= bet;
    *dealer_money -= bet;
    *pot += bet * 2;
    printf("Dealer matches $%d. Pot: $%d\n", bet, *pot);
    return 1;
}

void determine_winner(int player_rank, int dealer_rank, int *player_money, int *dealer_money, int *pot)
{
    if(player_rank > dealer_rank){printf("You win $%d!\n", *pot);*player_money += *pot;}
    else if(dealer_rank > player_rank){printf("Dealer wins $%d!\n", *pot);*dealer_money += *pot;}
    else{printf("Tie! Pot split.\n");*player_money += *pot / 2;*dealer_money += *pot - *pot / 2;}
    *pot = 0;
}
void print_game_rules()
{
printf("\n========== 5-CARD DRAW POKER RULES ==========\n\n");

printf("OBJECTIVE:\n");
printf("Create the strongest possible five-card poker hand.\n\n");

printf("HOW TO PLAY:\n");
printf("1. The game uses a standard deck of 52 cards.\n");
printf("2. Each player is dealt five cards.\n");
printf("3. Players examine their own cards.\n");
printf("4. Each player may discard and replace unwanted cards.\n");
printf("5. Players may keep all five cards if they wish.\n");
printf("6. Each player receives one opportunity to draw new cards.\n");
printf("7. After drawing, all players reveal their hands.\n");
printf("8. The player with the highest-ranking hand wins.\n");
printf("9. If both hands have equal rankings, card values determine the winner.\n");
printf("10. If both hands are identical in value, the game is a tie.\n\n");

printf("HAND RANKINGS (Highest to Lowest):\n");
printf("1. Royal Flush     - Ace, King, Queen, Jack, Ten of the same suit.\n");
printf("2. Straight Flush  - Five consecutive cards of the same suit.\n");
printf("3. Four of a Kind  - Four cards of the same rank.\n");
printf("4. Full House      - Three of a kind and one pair.\n");
printf("5. Flush           - Five cards of the same suit.\n");
printf("6. Straight        - Five consecutive cards of any suit.\n");
printf("7. Three of a Kind - Three cards of the same rank.\n");
printf("8. Two Pair        - Two separate pairs of matching cards.\n");
printf("9. One Pair        - Two cards of the same rank.\n");
printf("10. High Card      - The highest card when no other hand qualifies.\n\n");

printf("ADDITIONAL RULES:\n");
printf("- Aces can be high or low when forming a straight.\n");
printf("- All four suits have equal value.\n");
printf("- No duplicate cards are allowed.\n");
printf("- Discarded cards cannot be drawn again during the same hand.\n");
printf("- Remaining unmatched cards may be used to break ties.\n");
printf("- This version does not include betting.\n\n");

printf("=============================================\n");
}