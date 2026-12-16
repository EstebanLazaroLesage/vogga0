#include "board.h"

void	play_move(t_board *board, t_move move)
{
	char	temp;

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
		if (move.start < 0 || !is_legal(board, move))
		{
			printf(" === Wrong move === \n");
			continue ;
		}
		play_move(board, move);
		board->turn++;
		printf("start: %d, end: %d", move.start, move.end);
	}
	return (1);
}
