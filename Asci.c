void print_card(int player_cards[5], int face_down_cards[5], int sweet_player_cards[5], int sweet_face_down_cards[5])
{
    const char *rank[] = {"", "A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};
    const char *sweet[] = {"", "♥", "♦", "♣", "♠"};

    printf("Player Cards:\n\n");
    for(int i = 0; i < 5; i++){printf("+-----+ ");}
    printf("\n");
    for(int i = 0; i < 5; i++){printf("|%-5s| ", rank[player_cards[i]]);}
    printf("\n");
    for(int i = 0; i < 5; i++){printf("|  %s  | ", sweet[sweet_player_cards[i]]);}
    printf("\n");
    for(int i = 0; i < 5; i++){printf("|%5s| ", rank[player_cards[i]]);}
    printf("\n");
    for(int i = 0; i < 5; i++){printf("+-----+ ");}
    printf("\n\n");

    printf("Face Down Cards:\n\n");
    for(int i = 0; i < 5; i++){printf("+-----+ ");}
    printf("\n");
    for(int i = 0; i < 5; i++){printf("|#####| ");}
    printf("\n");
    for(int i = 0; i < 5; i++){printf("|# X #| ");}
    printf("\n");
    for(int i = 0; i < 5; i++){printf("|#####| ");}
    printf("\n");
    for(int i = 0; i < 5; i++){printf("+-----+ ");}
    printf("\n");
}