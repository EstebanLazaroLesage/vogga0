// Les regles du jeu : est-ce qu'un coup est permis ? (src/rules/)
//
// Attention aux conventions de retour :
//   is_legal          1 = coup legal,          0 = interdit
//   is_check          1 = laisse son roi en echec (donc interdit), 0 = ok
//   is_attacked       1 = case attaquee,       0 = non
//   piece_move, *_move, slide_move   0 = deplacement ok, 1 = interdit

#ifndef RULES_H
# define RULES_H
# include "board.h"

// au plus 218 coups legaux dans une position d'echecs : 256 laisse de la marge
# define MAX_MOVES 256

// liste des coups legaux d'UNE position (a regenerer apres chaque coup joue).
// moves[0] .. moves[count - 1] sont remplis, le reste n'est jamais lu.
// count sert aussi d'indice pour ajouter le coup suivant ; count = 0 la vide.
// Variable locale (pile), pas de malloc ; ne pas la mettre dans t_board.
typedef struct s_move_list
{
	t_move		moves[MAX_MOVES];
	int			count;
}				t_move_list;

/* src/rules/is_legal.c : point d'entree, verifie tout */
int				is_legal(t_board *board, t_move move);
int				piece_move(t_board *board, t_move move);

/* src/rules/is_check.c : le coup laisse-t-il son propre roi en echec ? */
int				is_check(t_board *board, t_move move);

/* src/rules/is_attacked.c : la case est-elle attaquee par cette couleur ? */
int				is_attacked(t_board *board, int square, int by_white);

/* src/rules/generate_moves.c : coups legaux du joueur au trait
   (list.count = 0 avant l'appel) */
void			gen_legal_moves(t_board *board, t_move_list *list);

/* src/rules/mate.c : remplit list avec les coups legaux.
   ONGOING = 0 : "if (mate(...))" est vrai pour toute fin de partie */
typedef enum e_game_state
{
	ONGOING,
	CHECKMATE,
	STALEMATE
}				t_game_state;

t_game_state	mate(t_board *board, t_move_list *list);

/* src/rules/moves/ : deplacement propre a chaque piece (geometrie seule) */
int				pawn_move(t_board *board, t_move move);
int				knight_move(t_board *board, t_move move);
int				bishop_move(t_board *board, t_move move);
int				rook_move(t_board *board, t_move move);
int				queen_move(t_board *board, t_move move);
int				king_move(t_board *board, t_move move);
int				slide_move(t_board *board, t_move move);

#endif
