#include "board.h"

// meme convention que is_pinned / is_check : 0 = ok, 1 = coup interdit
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
