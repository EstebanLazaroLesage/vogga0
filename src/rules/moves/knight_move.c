#include "rules.h"

// 0 for an L-shaped jump, 1 otherwise (knights jump, nothing blocks them)
int	knight_move(t_board *board, t_move move)
{
	(void)board;
	if ((abs(move.delta_col) == 1 && abs(move.delta_row) == 2)
		|| (abs(move.delta_col) == 2 && abs(move.delta_row) == 1))
		return (0);
	return (1);
}
