#include "board.h"

// meme convention que is_pinned / is_check : 0 = ok, 1 = coup interdit
int pawn_move(t_board *board, t_move move)
{
	int dir;
	int capt;

	dir = isupper(board->board[move.start]) ? 1 : -1;
	capt = isupper(board->board[move.end]) ? 1 : -1;
	if (board->board[move.end] == '.' && (move.end - move.start) == 8 * dir)
		return (0);
	else if (move.start >= 8 && move.start <= 15)
	{
		if ()
	}
	else if ()
	{}
}
int	pawn_move(t_board *board, t_move move)
{
	int	dir;
	int	capt;

	dir = isupper(board->board[move.start]) ? 1 : -1;
	capt = isupper(board->board[move.end]) ? 1 : -1;
	if ((move.end - move.start) * dir < 0)
		return (1);
	if (move.end - move.start == 7 * dir || move.end - move.start == 9 * dir)
	{
		if (board->board[move.end] == '.' || dir == capt)
			return (1);
	}
	if (move.start >= 8 && move.start <= 15)
	{
		if ((move.end - move.start) % dir)
			return (1);
	}
	return (0);
}
