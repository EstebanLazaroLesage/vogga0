#include "ai.h"
#include "rules.h"

// Good moves first: alpha-beta prunes earlier, the score does not change

// capture, en passant capture or promotion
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

// '.' = en passant capture (empty end square)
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

// swaps two moves and their scores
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

// MVV-LVA (x 16: the victim always outweighs the attacker) + 1000 to come
// before quiet moves (0); promotion = one extra queen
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

// descending bubble sort, stable: equal scores keep their order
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

// in-place filtering: counter <= i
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

// sorts all moves: captures first, best ones first, then quiet moves
void	order_moves(t_board *board, t_move_list *move_list)
{
	int	score[MAX_MOVES];

	for (int i = 0; i < move_list->count; i++)
		score[i] = move_score(board, move_list->moves[i]);
	sort_moves(move_list, score);
}
