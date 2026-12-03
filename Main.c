#include "Source.h"
#include "Asci.h"

int main(void)
{
    int player_money = 1000;
    int dealer_money = 1000;
    int round = 1;
    int choice = 0;
    srand((unsigned)time(NULL));
    do
    {
        printf("\nDo you want to:\n");
        printf("1. Print The Rules For The Game\n");
        printf("2. Play The Game\n");
        printf("3. Exit The Game\n");
        printf("4. See Ryuko Matoi\n\n");
        printf("Enter Your Choice: ");
        scanf("%d", &choice);
        if(choice == 1){print_game_rules();}
        else if(choice == 2){
        do
        {
        int deck[4][13] = {0};
        Hand player = {0};
        Hand dealer = {0};
        int next_card = 11;
        int pot = 0;

        printf("\n=======================================\n");
        printf("         FIVE CARD DRAW - HAND %d\n", round);
        printf("=======================================\n");

        shuffle(deck);
        deal(deck, &player, &dealer);

        print_dealer(dealer.cards, 0);
        print_card(player.cards);
        print_hand_rank(are_pair(player.cards));

        if(betting(&player_money, &dealer_money, &pot))
        {
            replace_cards(deck, player.cards, &next_card);
            dealer_draw(deck, dealer.cards, &next_card);

            print_card(player.cards);
            print_hand_rank(are_pair(player.cards));

            if(betting(&player_money, &dealer_money, &pot))
            {
                int player_rank = are_pair(player.cards);
                int dealer_rank = are_pair(dealer.cards);

                print_dealer(dealer.cards, 1);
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
        } while(read_number("Play again? (1 = yes, 0 = no): ", 0, 1) == 1);}
        if(choice == 4){print_ryuko();}
    }while (choice != 3);
printf("\nGAME OVER\n");
return 0;
}