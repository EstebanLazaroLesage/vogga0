#include "rules.h"

static int	get_sign(int num)
{
	return ((num > 0) - (num < 0));
}

// 1 si une piece bloque entre start et end (end non teste)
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
