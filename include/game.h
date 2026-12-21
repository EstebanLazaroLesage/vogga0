// Deroulement d'une partie : boucle saisie -> verification -> coup (src/game/)

#ifndef GAME_H
# define GAME_H
# include "board.h"

// profondeur de recherche de l'IA, en demi-coups (>= 1)
# define AI_DEPTH 6

/* src/game/game_loop.c : l'humain joue human_side, l'IA l'autre camp */
int	game_loop(t_board *board, int human_side);

#endif
