#include "rules.h"

// 0 if the move is a clear diagonal or straight line, 1 otherwise
int	queen_move(t_board *board, t_move move)
{
	if (tolower(board->board[move.start]) != 'q')
		return (1);
	if ((abs(move.delta_col) == abs(move.delta_row) && move.delta_col)
		|| ((move.delta_col == 0) ^ (move.delta_row == 0)))
		return (slide_move(board, move));
	return (1);
}
