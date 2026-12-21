// The board and moves: types shared by the whole project, and the
// functions that create or change a board (src/board/)

#ifndef BOARD_H
# define BOARD_H
# include <ctype.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>

// special values of start returned by get_move:
// invalid input, or closed input (Ctrl-D)
# define MOVE_INVALID -1
# define MOVE_EOF -2

// sides, compared with turn % 2: even turn = white to move
# define WHITE 0
# define BLACK 1

typedef struct s_castle
{
	int			long_castle;
	int			castle;
}				t_castle;

// board: 64 squares, index = rank * 8 + file (a1 = 0, h1 = 7, h8 = 63).
//        '.' = empty, UPPERCASE = white, lowercase = black (PNBRQK)
// turn: number of moves played, even = white to move
// en_passant: square where en passant is possible, -1 otherwise
// king_white / king_black: square of each king
// No pointers: a t_board is copied with a plain assignment (copy = *board)
typedef struct s_board
{
	char		board[64];
	t_castle	castle_white;
	t_castle	castle_black;
	int			turn;
	int			en_passant;
	int			check;
	int			king_white;
	int			king_black;
}				t_board;

// start / end: indices in board->board (rank 1 = 0..7, file a = 0),
// -1 if invalid
// delta_col / delta_row: signed offset (end - start) in files and ranks,
// e.g. e2e4 -> delta_col = 0, delta_row = 2
typedef struct s_move
{
	int			start;
	int			end;
	int			delta_col;
	int			delta_row;
}				t_move;

/* src/board/init_board.c */
int				init_board(t_board *board);

/* src/board/make_move.c */
t_move			make_move(int start, int end);

/* src/board/play_move.c */
void			play_move(t_board *board, t_move move);

#endif
