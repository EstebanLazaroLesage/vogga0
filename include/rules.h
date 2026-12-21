// The rules of the game: is a move allowed? (src/rules/)
//
// Watch the return conventions:
//   is_legal          1 = legal move,          0 = forbidden
//   is_check          1 = leaves its own king in check (so forbidden), 0 = ok
//   is_attacked       1 = square attacked,     0 = not attacked
//   piece_move, *_move, slide_move   0 = movement ok, 1 = forbidden

#ifndef RULES_H
# define RULES_H
# include "board.h"

// at most 218 legal moves in a chess position: 256 leaves some room
# define MAX_MOVES 256

// list of the legal moves of ONE position (regenerate it after each move).
// moves[0] .. moves[count - 1] are filled, the rest is never read.
// count is also the index where the next move goes; count = 0 empties it.
// Local variable (stack), no malloc; do not put it in t_board.
typedef struct s_move_list
{
	t_move		moves[MAX_MOVES];
	int			count;
}				t_move_list;

/* src/rules/is_legal.c: entry point, checks everything */
int				is_legal(t_board *board, t_move move);
int				piece_move(t_board *board, t_move move);

/* src/rules/is_check.c: does the move leave its own king in check? */
int				is_check(t_board *board, t_move move);

/* src/rules/is_attacked.c: is the square attacked by this color? */
int				is_attacked(t_board *board, int square, int by_white);

/* src/rules/generate_moves.c: legal moves of the side to move
   (list.count = 0 before the call) */
void			gen_legal_moves(t_board *board, t_move_list *list);

/* src/rules/mate.c: fills list with the legal moves.
   ONGOING = 0: "if (mate(...))" is true for any end of game */
typedef enum e_game_state
{
	ONGOING,
	CHECKMATE,
	STALEMATE
}				t_game_state;

t_game_state	mate(t_board *board, t_move_list *list);

/* src/rules/moves/: movement rules of each piece (geometry only) */
int				pawn_move(t_board *board, t_move move);
int				knight_move(t_board *board, t_move move);
int				bishop_move(t_board *board, t_move move);
int				rook_move(t_board *board, t_move move);
int				queen_move(t_board *board, t_move move);
int				king_move(t_board *board, t_move move);
int				slide_move(t_board *board, t_move move);

#endif
