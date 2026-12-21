#include "ai.h"
#include "rules.h"

// les blancs prennent le max, les noirs le min ; quiescence a depth == 0
int	minimax(t_board *board, int depth, int alpha, int beta)
{
	int			extremum;
	t_board		copy;
	t_move_list	move_list;
	int			cur_eval;
	int			is_mate;

	if (!depth)
		return (quiescence(board, alpha, beta));
	is_mate = mate(board, &move_list);
	if (is_mate == CHECKMATE)
		return (!(board->turn % 2) ? -(MATE_SCORE + depth) : MATE_SCORE
			+ depth);
	else if (is_mate == STALEMATE)
		return (0);
	order_moves(board, &move_list);
	if (!(board->turn % 2))
	{
		extremum = -INF_SCORE;
		for (int i = 0; i < move_list.count; i++)
		{
			copy = *board;
			play_move(&copy, move_list.moves[i]);
			cur_eval = minimax(&copy, depth - 1, alpha, beta);
			extremum = cur_eval > extremum ? cur_eval : extremum;
			alpha = cur_eval > alpha ? cur_eval : alpha;
			if (beta <= alpha)
				break ;
		}
		return (extremum);
	}
	else
	{
		extremum = INF_SCORE;
		for (int i = 0; i < move_list.count; i++)
		{
			copy = *board;
			play_move(&copy, move_list.moves[i]);
			cur_eval = minimax(&copy, depth - 1, alpha, beta);
			extremum = cur_eval < extremum ? cur_eval : extremum;
			beta = cur_eval < beta ? cur_eval : beta;
			if (beta <= alpha)
				break ;
		}
		return (extremum);
	}
}
