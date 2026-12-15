#ifndef BOARD_H
# define BOARD_H
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <strings.h>

# define RANKS "01234567"

typedef struct s_castle
{
	int			long_castle;
	int			castle;
}				t_castle;

typedef struct s_board
{
	char		*board;
	t_castle	*castle_white;
	t_castle	*castle_black;
}				t_board;

/* board.c */
int				init_board(t_board *board);
void			print_board(t_board *board);

/* parsing/parse.c */
int				get_move(void);

#endif
