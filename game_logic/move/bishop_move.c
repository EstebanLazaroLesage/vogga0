#include "board.h"

// meme convention que is_pinned / is_check : 0 = ok, 1 = coup interdit
int	bishop_move(t_board *board, t_move move)
{
	if (tolower(board->board[move.start]) != 'b')
		return (1);
	if (abs(move.delta_col) == abs(move.delta_row) && move.delta_col != 0)
		return (slide_move(board, move));
	else
		return (1);
}
