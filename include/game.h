// Running a game: loop input -> check -> move (src/game/)

#ifndef GAME_H
# define GAME_H
# include "board.h"

// AI search depth, in plies (>= 1)
# define AI_DEPTH 6

/* src/game/game_loop.c: the human plays human_side, the AI the other side */
int	game_loop(t_board *board, int human_side);

#endif
