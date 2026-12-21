#include "rules.h"

// 0 if the move is a clear straight line, 1 otherwise
int	rook_move(t_board *board, t_move move)
{
	if (tolower(board->board[move.start]) != 'r')
		return (1);
	if ((!move.delta_col && move.delta_row) || (move.delta_col
			&& !move.delta_row))
		return (slide_move(board, move));
	else
		return (1);
}
