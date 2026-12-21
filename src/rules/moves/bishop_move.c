#include "rules.h"

// 0 if the move is a clear diagonal, 1 otherwise
int	bishop_move(t_board *board, t_move move)
{
	if (tolower(board->board[move.start]) != 'b')
		return (1);
	if (abs(move.delta_col) == abs(move.delta_row) && move.delta_col != 0)
		return (slide_move(board, move));
	else
		return (1);
}
