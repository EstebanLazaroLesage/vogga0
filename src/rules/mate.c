#include "rules.h"

// no legal move: CHECKMATE if the king is attacked, STALEMATE otherwise
t_game_state	mate(t_board *board, t_move_list *list)
{
	int	white_to_move;
	int	king_square;

	list->count = 0;
	gen_legal_moves(board, list);
	if (list->count > 0)
		return (ONGOING);
	white_to_move = !(board->turn % 2);
	king_square = white_to_move ? board->king_white : board->king_black;
	if (is_attacked(board, king_square, !white_to_move))
		return (CHECKMATE);
	return (STALEMATE);
}
