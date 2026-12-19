#include "board.h"

void	play_move(t_board *board, t_move move)
{
	char	piece;
	int		dir;

	piece = board->board[move.start];
	dir = -1;
	if (isupper(piece))
		dir = 1;
	if (tolower(piece) == 'p' && move.end == board->en_passant)
		board->board[move.end - 8 * dir] = '.';
	board->board[move.end] = piece;
	board->board[move.start] = '.';
	board->en_passant = -1;
	if (tolower(piece) == 'p' && abs(move.delta_row) == 2)
		board->en_passant = move.start + 8 * dir;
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
		if (move.start == MOVE_EOF)
		{
			printf("\n");
			return (0);
		}
		printf("%d%d", move.start, move.end);
		if (move.start < 0 || !is_legal(board, move))
		{
			printf("start: %d, end: %d", move.start, move.end);
			wrong_move = 1;
			continue ;
		}
		play_move(board, move);
		board->turn++;
		printf("start: %d, end: %d, en_passant: %d", move.start, move.end,
			board->en_passant);
	}
	return (1);
}
