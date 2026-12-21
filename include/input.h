// Lecture des coups tapes par le joueur (src/input/)

#ifndef INPUT_H
# define INPUT_H
# include "board.h"

/* src/input/parse_move.c : "e2e4" -> t_move */
t_move			get_move(void);

/* src/input/get_side.c : WHITE ou BLACK, MOVE_EOF sur Ctrl-D */
int				get_side(void);

/* src/input/read_line.c : 0 sur Ctrl-D */
int				read_line(char *line, int size);

#endif
