#include "board.h"

// 1 si le pion avance de deux cases depuis sa rangee de depart (rangee 2 pour
// les blancs, 7 pour les noirs) avec les deux cases devant lui vides, 0 sinon
int	is_valid_double_push(t_board *board, t_move move, int dir)
{
	int	start_row;

	start_row = 1;
	if (dir == -1)
		start_row = 6;
	return (move.delta_col == 0 && move.delta_row == 2 * dir
		&& move.start / 8 == start_row
		&& board->board[move.start + 8 * dir] == '.'
		&& board->board[move.end] == '.');
}

// 1 si la case d'arrivee contient une piece (sa couleur est verifiee par
// is_legal) ou si c'est la case de prise en passant, 0 sinon
int	is_valid_capture(t_board *board, t_move move)
{
	if (board->board[move.end] != '.')
		return (1);
	return (board->en_passant != -1 && move.end == board->en_passant);
}

// meme convention que is_pinned / is_check : 0 = ok, 1 = coup interdit
// dir : sens de marche du pion en rangees, +1 pour les blancs,
// -1 pour les noirs
int	pawn_move(t_board *board, t_move move)
{
	int	dir;

	if (tolower(board->board[move.start]) != 'p')
		return (1);
	dir = -1;
	if (isupper(board->board[move.start]))
		dir = 1;
	if (move.delta_col == 0 && move.delta_row == dir
		&& board->board[move.end] == '.')
		return (0);
	if (is_valid_double_push(board, move, dir))
		return (0);
	if (abs(move.delta_col) == 1 && move.delta_row == dir
		&& is_valid_capture(board, move))
		return (0);
	return (1);
}
