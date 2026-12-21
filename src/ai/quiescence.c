#include "ai.h"
#include "rules.h"

// joue les prises jusqu'a une position calme ; ne rien prendre (stand pat)
// est toujours possible, la note actuelle est donc un plancher
int	quiescence(t_board *board, int alpha, int beta)
{
	int			cur_eval;
	int			best;
	t_board		copy;
	t_move_list	move_list;

	cur_eval = evaluate_white(board);
	best = cur_eval;
	if (!(board->turn % 2))
	{
		if (best >= beta)
			return (best);
		alpha = best > alpha ? best : alpha;
	}
	else
	{
		if (best <= alpha)
			return (best);
		beta = best < beta ? best : beta;
	}
	move_list.count = 0;
	gen_legal_moves(board, &move_list);
	order_capture(board, &move_list);
	if (!(board->turn % 2))
	{
		for (int i = 0; i < move_list.count; i++)
		{
			copy = *board;
			play_move(&copy, move_list.moves[i]);
			cur_eval = quiescence(&copy, alpha, beta);
			best = cur_eval > best ? cur_eval : best;
			alpha = cur_eval > alpha ? cur_eval : alpha;
			if (beta <= alpha)
				break ;
		}
	}
	else
	{
		for (int i = 0; i < move_list.count; i++)
		{
			copy = *board;
			play_move(&copy, move_list.moves[i]);
			cur_eval = quiescence(&copy, alpha, beta);
			best = cur_eval < best ? cur_eval : best;
			beta = cur_eval < beta ? cur_eval : beta;
			if (beta <= alpha)
				break ;
		}
	}
	return (best);
}
