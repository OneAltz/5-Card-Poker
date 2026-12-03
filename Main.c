#include "Source.h"
#include "Asci.h"

int main(void)
{
    int player_money = 1000;
    int dealer_money = 1000;
    int round = 1;

    srand((unsigned)time(NULL));

    do
    {
        int deck[4][13] = {0};
        player_cards player[5] = {0};
        dealer_cards dealer[5] = {0};
        int next_card = 11;
        int pot = 0;

        printf("\n=======================================\n");
        printf("         FIVE CARD DRAW - HAND %d\n", round);
        printf("=======================================\n");
        shuffle(deck);
        deal(deck, player, dealer);
        print_dealer(dealer, 0);
        print_card(player);
        print_hand_rank(are_pair(player));

        if(betting(&player_money, &dealer_money, &pot))
        {
            replace_cards(deck, player, &next_card);
            dealer_draw(deck, dealer, &next_card);
            print_card(player);
            print_hand_rank(are_pair(player));

            /* One more betting opportunity after drawing. */
            if(betting(&player_money, &dealer_money, &pot))
            {
                int player_rank = are_pair(player);
                int dealer_rank = are_pair(dealer);
                print_dealer(dealer, 1);
                print_hand_rank(dealer_rank);
                determine_winner(player_rank, dealer_rank, &player_money, &dealer_money, &pot);
            }
            else{printf("You folded.\n");dealer_money += pot;}
        }
        else{printf("You folded.\n");dealer_money += pot;}

        printf("\nPlayer: $%d | Dealer: $%d\n", player_money, dealer_money);
        if(player_money == 0 || dealer_money == 0)
        {
            if(read_number("Reset both balances? (1 = yes, 0 = no): ", 0, 1) != 1){break;}
            player_money = 1000;
            dealer_money = 1000;
        }
        round++;
    } while(read_number("Play again? (1 = yes, 0 = no): ", 0, 1) == 1);

    printf("\nGAME OVER\n");
    return 0;
}
