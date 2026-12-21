#include "ai.h"
#include "rules.h"

// les blancs gardent la plus grande note, les noirs la plus petite
t_move	best_move(t_board *board, int depth)
{
	t_move_list	move_list;
	t_board		board_copy;
	t_move		chosen;
	int			best;
	int			cur_eval;
	int			white_to_move;

	white_to_move = !(board->turn % 2);
	best = white_to_move ? -INF_SCORE : INF_SCORE;
	chosen = make_move(MOVE_INVALID, MOVE_INVALID);
	move_list.count = 0;
	gen_legal_moves(board, &move_list);
	for (int i = 0; i < move_list.count; i++)
	{
		board_copy = *board;
		play_move(&board_copy, move_list.moves[i]);
		if (white_to_move)
			cur_eval = minimax(&board_copy, depth - 1, best, INF_SCORE);
		else
			cur_eval = minimax(&board_copy, depth - 1, -INF_SCORE, best);
		if ((white_to_move && cur_eval > best) || (!white_to_move
				&& cur_eval < best))
		{
			best = cur_eval;
			chosen = move_list.moves[i];
		}
	}
	return (chosen);
}
