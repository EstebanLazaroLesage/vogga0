// Board rendering in the terminal (src/display/)

#ifndef DISPLAY_H
# define DISPLAY_H
# include "board.h"

/* src/display/print_board.c: flipped = 1 -> seen from black's side */
void			print_board(t_board *board, int flipped);

#endif
