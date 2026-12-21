#include "board.h"

// sets up the starting position, white to move
int	init_board(t_board *board)
{
	bzero(board, sizeof(t_board));
	board->en_passant = -1;
	memcpy(board->board,
		"RNBQKBNRPPPPPPPP................................pppppppprnbqkbnr", 64);
	board->castle_white.castle = 1;
	board->castle_white.long_castle = 1;
	board->castle_black.castle = 1;
	board->castle_black.long_castle = 1;
	board->king_white = 4;
	board->king_black = 60;
	return (1);
}
