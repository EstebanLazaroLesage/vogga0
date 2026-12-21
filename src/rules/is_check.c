#include "rules.h"

// plays the move on a copy, then checks whether the mover's king is attacked
int	is_check(t_board *board, t_move move)
{
	t_board	copy_board;
	int		king_square;

	copy_board = *board;
	play_move(&copy_board, move);
	king_square = copy_board.turn
		% 2 ? copy_board.king_white : copy_board.king_black;
	return (is_attacked(&copy_board, king_square, !(copy_board.turn % 2)));
}
