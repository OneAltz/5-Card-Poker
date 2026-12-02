#ifndef ASCI_H
#define ASCI_H
#include "Source.h"

// Finds an untried shot using known hits, misses, and remaining ship sizes.
void print_card(int player_cards[5], int face_down_cards[5], int sweet_player_cards[5], int sweet_face_down_cards[5]);
#endif