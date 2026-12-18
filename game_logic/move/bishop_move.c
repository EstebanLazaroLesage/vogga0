#include "board.h"

static int	get_sign(int num)
{
	return (num < 0 ? 1 : -1);
}

// TODO: verifier le deplacement du bishop
// meme convention que is_pinned / is_check : 0 = ok, 1 = coup interdit
int	bishop_move(t_board *board, t_move move)
{
	int	delta_col;
	int	delta_row;
	int	step;

	delta_col = move.col_end - move.col_start;
	delta_row = move.row_end - move.row_start;
	step = get_sign(delta_col) * 8 + get_sign(delta_row);
	if (tolower(board->board[move.start]) != 'b')
		return (1);
	else if (abs(delta_col) != abs(delta_row))
		return (1);
	while (board->board[delta_col * 8 + delta_row] == '.')
		// start + step
}
