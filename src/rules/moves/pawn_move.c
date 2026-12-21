#include "rules.h"

static int	is_valid_double_push(t_board *board, t_move move, int dir)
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

// piece sur la case d'arrivee (couleur verifiee par is_legal) ou en passant
static int	is_valid_capture(t_board *board, t_move move)
{
	if (board->board[move.end] != '.')
		return (1);
	return (board->en_passant != -1 && move.end == board->en_passant);
}

// dir : +1 pour les blancs, -1 pour les noirs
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
