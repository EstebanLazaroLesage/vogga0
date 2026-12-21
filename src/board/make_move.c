#include "board.h"

// computes the signed offsets, e.g. e2e4 -> delta_col = 0, delta_row = 2
t_move	make_move(int start, int end)
{
	t_move	move;

	move.start = start;
	move.end = end;
	move.delta_col = end % 8 - start % 8;
	move.delta_row = end / 8 - start / 8;
	return (move);
}
