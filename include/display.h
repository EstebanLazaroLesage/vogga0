// Affichage du plateau dans le terminal (src/display/)

#ifndef DISPLAY_H
# define DISPLAY_H
# include "board.h"

/* src/display/print_board.c : flipped = 1 -> vu du cote des noirs */
void			print_board(t_board *board, int flipped);

#endif
