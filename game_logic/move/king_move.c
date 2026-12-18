#include "board.h"

// TODO: verif si move mets king en echec
// meme convention que is_pinned / is_check : 0 = ok, 1 = coup interdit
int	king_move(t_board *board, t_move move)
{
	if (tolower(board->board[move.start]) != 'k')
		return (1);
	if (abs(move.delta_col) <= 1 && abs(move.delta_row) <= 1)
		return (0);
	return (1);
}
