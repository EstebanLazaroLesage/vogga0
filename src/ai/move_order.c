#include "ai.h"
#include "rules.h"

// Les bons coups d'abord : alpha-beta coupe plus tot, la note ne change pas

// prise, prise en passant ou promotion
static int	is_capture(t_board *board, t_move move)
{
	int	is_pawn;

	is_pawn = tolower(board->board[move.start]) == 'p';
	if (board->board[move.end] != '.')
		return (1);
	if (is_pawn && move.end == board->en_passant)
		return (1);
	if (is_pawn && (move.end / 8 == 7 || move.end / 8 == 0))
		return (1);
	return (0);
}

// '.' = prise en passant (case d'arrivee vide)
static int	capture_value(char piece)
{
	switch (tolower(piece))
	{
	case 'n':
	case 'b':
		return (3);
	case 'r':
		return (5);
	case 'q':
		return (9);
	default:
		return (1);
	}
}

static void	swap_moves(t_move_list *move_list, int *score, int a, int b)
{
	t_move	move;
	int		tmp;

	move = move_list->moves[a];
	move_list->moves[a] = move_list->moves[b];
	move_list->moves[b] = move;
	tmp = score[a];
	score[a] = score[b];
	score[b] = tmp;
}

// MVV-LVA (x 16 : la victime prime toujours sur l'attaquant) + 1000 pour
// passer avant les coups calmes (0) ; promotion = une dame en plus
static int	move_score(t_board *board, t_move move)
{
	int	score;

	if (!is_capture(board, move))
		return (0);
	score = 1000 + capture_value(board->board[move.end]) * 16
		- capture_value(board->board[move.start]);
	if (tolower(board->board[move.start]) == 'p'
		&& (move.end / 8 == 7 || move.end / 8 == 0))
		score += 8 * 16;
	return (score);
}

// tri a bulles decroissant, stable : a score egal, l'ordre est garde
static void	sort_moves(t_move_list *move_list, int *score)
{
	int	swapped;

	swapped = 1;
	for (int end = move_list->count - 1; end > 0 && swapped; end--)
	{
		swapped = 0;
		for (int i = 0; i < end; i++)
		{
			if (score[i] < score[i + 1])
			{
				swap_moves(move_list, score, i, i + 1);
				swapped = 1;
			}
		}
	}
}

// filtrage sur place : counter <= i
void	order_capture(t_board *board, t_move_list *move_list)
{
	int		score[MAX_MOVES];
	int		counter;
	t_move	move;

	counter = 0;
	for (int i = 0; i < move_list->count; i++)
	{
		move = move_list->moves[i];
		if (!is_capture(board, move))
			continue ;
		move_list->moves[counter] = move;
		score[counter] = move_score(board, move);
		counter++;
	}
	move_list->count = counter;
	sort_moves(move_list, score);
}

void	order_moves(t_board *board, t_move_list *move_list)
{
	int	score[MAX_MOVES];

	for (int i = 0; i < move_list->count; i++)
		score[i] = move_score(board, move_list->moves[i]);
	sort_moves(move_list, score);
}
