#include "rules.h"

// -1, 0 or 1
static int	get_sign(int num)
{
	return ((num > 0) - (num < 0));
}

// 1 if a piece blocks the way between start and end (end not tested)
int	slide_move(t_board *board, t_move move)
{
	int	step;

	step = get_sign(move.delta_row) * 8 + get_sign(move.delta_col);
	for (int sq = move.start + step; sq != move.end; sq += step)
	{
		if (board->board[sq] != '.')
			return (1);
	}
	return (0);
}
