// Le plateau et les coups : types partages par tout le projet, et les
// fonctions qui creent ou modifient un plateau (src/board/)

#ifndef BOARD_H
# define BOARD_H
# include <ctype.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>

// valeurs speciales de start renvoyees par get_move :
// saisie invalide, ou entree fermee (Ctrl-D)
# define MOVE_INVALID -1
# define MOVE_EOF -2

// camps, compares a turn % 2 : turn pair = trait aux blancs
# define WHITE 0
# define BLACK 1

typedef struct s_castle
{
	int			long_castle;
	int			castle;
}				t_castle;

// board : 64 cases, index = rangee * 8 + colonne (a1 = 0, h1 = 7, h8 = 63).
//         '.' = vide, MAJUSCULE = blanc, minuscule = noir (PNBRQK)
// turn : nombre de coups joues, pair = aux blancs de jouer
// en_passant : case de prise en passant possible, -1 sinon
// king_white / king_black : case de chaque roi
// Aucun pointeur : un t_board se copie par simple affectation (copy = *board)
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

/* src/board/init_board.c */
int				init_board(t_board *board);

/* src/board/make_move.c */
t_move			make_move(int start, int end);

/* src/board/play_move.c */
void			play_move(t_board *board, t_move move);

#endif
