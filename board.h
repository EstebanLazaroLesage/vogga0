#ifndef BOARD_H
# define BOARD_H
# include <ctype.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>

# define RANKS "01234567"
# define MOVE_EOF -2

typedef struct s_castle
{
	int			long_castle;
	int			castle;
}				t_castle;

typedef struct s_board
{
	char		board[64];
	t_castle	*castle_white;
	t_castle	*castle_black;
	int			turn;
	int			en_passant;
	int			check;
}				t_board;

// start / end : indices dans board->board (rangee 1 = 0..7, colonne a = 0),
// -1 si invalide
// delta_col / delta_row : deplacement signe (arrivee - depart) en colonnes et
// en rangees, ex: e2e4 -> delta_col = 0, delta_row = 2
typedef struct s_move
{
	int			start;
	int			end;
	int			delta_col;
	int			delta_row;
}				t_move;

/* game_logic/play.c */
void			play_move(t_board *board, t_move move);
int				mate(t_board *board);
int				game_loop(t_board *board);

/* game_logic/is_legal.c */
int				legal(t_board *board, t_move move);
int				is_legal(t_board *board, t_move move);

/* game_logic/is_pinned.c */
int				is_pinned(t_board *board, t_move move);

/* game_logic/is_check.c */
int				is_check(t_board *board, t_move move);

/* game_logic/move/ */
int				pawn_move(t_board *board, t_move move);
int				rook_move(t_board *board, t_move move);
int				bishop_move(t_board *board, t_move move);
int				knight_move(t_board *board, t_move move);
int				queen_move(t_board *board, t_move move);
int				king_move(t_board *board, t_move move);

/* game_logic/move/slide_move.c */
int				get_sign(int num);
int				slide_move(t_board *board, t_move move);

/* utils.c */
int				init_board(t_board *board);

/* display/print_board.c */
void			print_board(t_board *board);

/* parsing/parse.c */
t_move			get_move(void);

int				is_valid_capture(t_board *board, t_move move);
int				is_valid_double_push(t_board *board, t_move move, int dir);
#endif
