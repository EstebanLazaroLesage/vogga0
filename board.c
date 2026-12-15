#include "board.h"

int	init_board(t_board *board)
{
	bzero(board, sizeof(t_board));
	board->board = strdup("RNBQKBNRPPPPPPPP................................pppppppprnbqkbnr");
	board->castle_white = malloc(sizeof(t_castle));
	board->castle_black = malloc(sizeof(t_castle));
	if (!board->board || !board->castle_black || !board->castle_white)
		return (0);
	return (1);
}

void	print_board(t_board *board)
{
	printf("\n");
	for (int rank = 7; rank >= 0; rank--)
	{
		for (int file = 0; file < 8; file++)
			printf("%c", board->board[rank * 8 + file]);
		printf("\n");
	}
}

int	main(void)
{
	printf("%d", get_move());
	return (0);
}
