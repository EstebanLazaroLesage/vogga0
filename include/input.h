// Reading the moves typed by the player (src/input/)

#ifndef INPUT_H
# define INPUT_H
# include "board.h"

/* src/input/parse_move.c: "e2e4" -> t_move */
t_move			get_move(void);

/* src/input/get_side.c: WHITE or BLACK, MOVE_EOF on Ctrl-D */
int				get_side(void);

/* src/input/read_line.c: 0 on Ctrl-D */
int				read_line(char *line, int size);

#endif
