// L'IA (src/ai/) : best_move -> minimax -> quiescence -> evaluate_white.
// Notes en centiemes de pion, du point de vue des blancs (> 0 = blancs mieux).

#ifndef AI_H
# define AI_H
# include "board.h"
# include "rules.h"

// valeur de chaque piece, en centiemes de pion (le roi ne compte pas)
# define PAWN_VALUE 100
# define KNIGHT_VALUE 320
# define BISHOP_VALUE 330
# define ROOK_VALUE 500
# define QUEEN_VALUE 900

// plus grand que toute note possible, mat compris : point de depart quand on
// cherche le meilleur coup (pas INT_MIN / INT_MAX : -INT_MIN deborde)
# define INF_SCORE 1000000

// note d'un mat : plus grande que tout materiel (au plus 10 400), plus petite
// que INF_SCORE. On y ajoute la profondeur restante pour preferer le mat le
// plus rapide : MATE_SCORE + depth si les blancs matent, -(...) s'ils sont mates
# define MATE_SCORE 100000

/* src/ai/evaluate.c : materiel + tables de position */
int				evaluate_white(t_board *board);

/* src/ai/best_move.c : coup a jouer pour le joueur au trait (depth >= 1) */
t_move			best_move(t_board *board, int depth);

/* src/ai/minimax.c : recherche alpha-beta sur depth demi-coups.
   Appel initial : alpha = -INF_SCORE, beta = INF_SCORE */
int				minimax(t_board *board, int depth, int alpha, int beta);

/* src/ai/quiescence.c : prises seulement, jusqu'a une position calme */
int				quiescence(t_board *board, int alpha, int beta);

/* src/ai/move_order.c : tri MVV-LVA ; order_capture ne garde que les prises */
void			order_moves(t_board *board, t_move_list *move_list);
void			order_capture(t_board *board, t_move_list *move_list);

#endif
