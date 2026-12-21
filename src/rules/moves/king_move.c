#include "rules.h"

// castling right, corner held by its rook, empty squares in between, king
// not in check and not crossing an attacked square.
// The end square is checked afterwards by is_check
static int	is_valid_castle(t_board *board, t_move move)
{
	const t_castle	*rights;
	int				white;
	int				home;
	int				dir;
	int				rook;

	white = isupper(board->board[move.start]) != 0;
	home = white ? 4 : 60;
	rights = white ? &board->castle_white : &board->castle_black;
	if (move.start != home || move.delta_row != 0)
		return (0);
	dir = move.delta_col > 0 ? 1 : -1;
	if ((dir == 1 && !rights->castle) || (dir == -1 && !rights->long_castle))
		return (0);
	rook = dir == 1 ? home + 3 : home - 4;
	if (board->board[rook] != (white ? 'R' : 'r'))
		return (0);
	for (int sq = home + dir; sq != rook; sq += dir)
		if (board->board[sq] != '.')
			return (0);
	if (is_attacked(board, home, !white)
		|| is_attacked(board, home + dir, !white))
		return (0);
	return (1);
}

// 0 for a one-square step or a valid castling, 1 otherwise
int	king_move(t_board *board, t_move move)
{
	if (tolower(board->board[move.start]) != 'k')
		return (1);
	if (abs(move.delta_col) <= 1 && abs(move.delta_row) <= 1)
		return (0);
	if (abs(move.delta_col) == 2 && move.delta_row == 0)
		return (!is_valid_castle(board, move));
	return (1);
}
