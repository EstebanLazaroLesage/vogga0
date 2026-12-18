#include "board.h"

// TODO: verif si move mets king en echec
// meme convention que is_pinned / is_check : 0 = ok, 1 = coup interdit
int	king_move(t_board *board, t_move move)
{
	int	abs_delta;

	abs_delta = abs(move.end - move.start);
	if (tolower(board->board[move.start]) != 'k')
		return (1);
	switch (abs_delta)
	{
	case 8:
		return (0);
	case 1:
		return (0);
	case 9:
		return (0);
	case 7:
		return (0);
	default:
		return (1);
	}
}
