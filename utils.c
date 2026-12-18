#include "board.h"

int	init_board(t_board *board)
{
	bzero(board, sizeof(t_board));
	board->en_passant = -1;
	memcpy(board->board,
		"RNBQKBNRPPPPPPPP................................pppppppprnbqkbnr", 64);
	board->castle_white = malloc(sizeof(t_castle));
	board->castle_black = malloc(sizeof(t_castle));
	if (!board->castle_black || !board->castle_white)
		return (0);
	return (1);
}
