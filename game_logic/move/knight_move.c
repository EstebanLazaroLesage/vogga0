#include "board.h"

// meme convention que is_pinned / is_check : 0 = ok, 1 = coup interdit
int	knight_move(t_board *board, t_move move)
{
	int	abs_delta;

	abs_delta = abs(move.end - move.start);
	if (tolower(board->board[move.start]) != 'n')
		return (1);
	switch (abs_delta)
	{
	case 15:
		return (0);
	case 17:
		return (0);
	case 10:
		return (0);
	case 6:
		return (0);
	default:
		return (1);
	}
}
