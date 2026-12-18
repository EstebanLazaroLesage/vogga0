#include "board.h"

// meme convention que is_pinned / is_check : 0 = ok, 1 = coup interdit
int	knight_move(t_board *board, t_move move)
{
	if (tolower(board->board[move.start]) != 'n')
		return (1);
	if ((abs(move.delta_col) == 1 && abs(move.delta_row) == 2)
		|| (abs(move.delta_col) == 2 && abs(move.delta_row) == 1))
		return (0);
	return (1);
}
