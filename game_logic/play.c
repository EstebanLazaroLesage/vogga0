#include "board.h"

void	play_move(t_board *board, t_move move)
{
	char	temp;

	temp = board->board[move.start];
	board->board[move.end] = temp;
	board->board[move.start] = '.';
	if (board->en_passant != -1)
		board->en_passant = -1;
}

int	mate(t_board *board)
{
	(void)board;
	return (0);
}

int	game_loop(t_board *board)
{
	t_move	move;
	int		wrong_move;

	wrong_move = 0;
	while (1)
	{
		if (mate(board))
			break ;
		print_board(board);
		if (wrong_move)
			printf(" === Wrong move === \n");
		wrong_move = 0;
		move = get_move();
		printf("%d%d", move.start, move.end);
		if (move.start < 0 || !is_legal(board, move))
		{
			printf("start: %d, end: %d", move.start, move.end);
			wrong_move = 1;
			continue ;
		}
		play_move(board, move);
		board->turn++;
		printf("start: %d, end: %d", move.start, move.end);
	}
	return (1);
}
