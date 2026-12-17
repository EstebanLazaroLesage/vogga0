#include "board.h"

void	play_move(t_board *board, t_move move)
{
	char	temp;
	int		dir;

	dir = !!isupper(board->board[move.start]) ? 1 : -1;
	if (is_valid_double_push(board, move, dir)
		&& tolower(board->board[move.start]) == 'p')
		board->en_passant = move.start + 8 * dir;
	else
		board->en_passant = -1;
	temp = board->board[move.start];
	board->board[move.end] = temp;
	board->board[move.start] = '.';
}

int	mate(t_board *board)
{
	(void)board;
	return (0);
}

int	game_loop(t_board *board)
{
	t_move	move;

	while (1)
	{
		if (mate(board))
			break ;
		print_board(board);
		move = get_move();
		printf("%d%d", move.start, move.end);
		if (move.start < 0 || !is_legal(board, move))
		{
			printf("start: %d, end: %d", move.start, move.end);
			printf(" === Wrong move === \n");
			continue ;
		}
		play_move(board, move);
		board->turn++;
		printf("start: %d, end: %d", move.start, move.end);
	}
	return (1);
}
