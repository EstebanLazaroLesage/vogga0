#include "game.h"
#include "rules.h"
#include "display.h"
#include "input.h"
#include "ai.h"

// prints the AI move in coordinate notation, e.g. "e7e5"
static void	print_ai_move(t_move move)
{
	printf(" AI played: %c%d%c%d\n", 'a' + move.start % 8,
		move.start / 8 + 1, 'a' + move.end % 8, move.end / 8 + 1);
}

// alternates human and AI moves until checkmate, stalemate or Ctrl-D
int	game_loop(t_board *board, int human_side)
{
	t_move		move;
	t_move		ai_move;
	t_move_list	list;
	int			wrong_move;
	int			game_over;

	wrong_move = 0;
	ai_move = make_move(MOVE_INVALID, MOVE_INVALID);
	while (1)
	{
		// only exit after printing: the final position stays visible
		game_over = mate(board, &list) != ONGOING;
		print_board(board, human_side == BLACK);
		if (ai_move.start != MOVE_INVALID)
			print_ai_move(ai_move);
		if (game_over)
			break ;
		ai_move = make_move(MOVE_INVALID, MOVE_INVALID);
		if (wrong_move)
			printf(" === Wrong move === \n");
		wrong_move = 0;
		if (board->turn % 2 != human_side)
		{
			ai_move = best_move(board, AI_DEPTH);
			if (ai_move.start == MOVE_INVALID)
				break ;
			play_move(board, ai_move);
			continue ;
		}
		move = get_move();
		if (move.start == MOVE_EOF)
		{
			printf("\n");
			return (0);
		}
		printf("%d%d", move.start, move.end);
		if (move.start == MOVE_INVALID || !is_legal(board, move))
		{
			printf("start: %d, end: %d", move.start, move.end);
			wrong_move = 1;
			continue ;
		}
		play_move(board, move);
		printf("start: %d, end: %d, en_passant: %d, kings: %d %d", move.start,
			move.end, board->en_passant, board->king_white, board->king_black);
	}
	return (1);
}
