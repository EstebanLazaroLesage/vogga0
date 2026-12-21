// The AI (src/ai/): best_move -> minimax -> quiescence -> evaluate_white.
// Scores in centipawns, from white's point of view (> 0 = white is better).

#ifndef AI_H
# define AI_H
# include "board.h"
# include "rules.h"

// value of each piece, in centipawns (the king does not count)
# define PAWN_VALUE 100
# define KNIGHT_VALUE 320
# define BISHOP_VALUE 330
# define ROOK_VALUE 500
# define QUEEN_VALUE 900

// greater than any possible score, mate included: starting point when
// looking for the best move (not INT_MIN / INT_MAX: -INT_MIN overflows)
# define INF_SCORE 1000000

// score of a mate: greater than any material (at most 10 400), smaller than
// INF_SCORE. The remaining depth is added to prefer the fastest mate:
// MATE_SCORE + depth if white mates, -(...) if white is mated
# define MATE_SCORE 100000

/* src/ai/evaluate.c: material + piece-square tables */
int				evaluate_white(t_board *board);

/* src/ai/best_move.c: move to play for the side to move (depth >= 1) */
t_move			best_move(t_board *board, int depth);

/* src/ai/minimax.c: alpha-beta search over depth plies.
   Initial call: alpha = -INF_SCORE, beta = INF_SCORE */
int				minimax(t_board *board, int depth, int alpha, int beta);

/* src/ai/quiescence.c: captures only, until the position is quiet */
int				quiescence(t_board *board, int alpha, int beta);

/* src/ai/move_order.c: MVV-LVA sort; order_capture keeps only captures */
void			order_moves(t_board *board, t_move_list *move_list);
void			order_capture(t_board *board, t_move_list *move_list);

#endif
