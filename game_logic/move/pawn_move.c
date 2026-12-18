#include "board.h"

int	is_valid_double_push(t_board *board, t_move move, int dir)
{
	return ((move.end - move.start) == 16 * dir && ((dir == 1 && move.start >= 8
				&& move.start <= 15) || (dir == -1 && move.start >= 48
				&& move.start <= 55)) && board->board[move.start + 8
		* dir] == '.' && board->board[move.end] == '.');
}

int	is_valid_capture(t_board *board, t_move move)
{
	if (board->board[move.end] != '.' && board->en_passant != -1)
		return (0);
	else if (board->en_passant != -1 && move.end == board->en_passant)
		return (0);
	return (1);
}

// meme convention que is_pinned / is_check : 0 = ok, 1 = coup interdit
int	pawn_move(t_board *board, t_move move)
{
	int	abs_delta;

	abs_delta = abs(move.end - move.start);
	if (tolower(board->board[move.start]) != 'p')
		return (1);
	switch (abs_delta)
	{
	case 8:
		return (0);
	case 7:
		if (is_valid_capture(board, move))
			return (0);
		break ;
	case 9:
		if (is_valid_capture(board, move))
			return (0);
		break ;
	case 16:
		if (is_valid_double_push(board, move,
				!!isupper(board->board[move.start]) ? 1 : -1))
			return (0);
		break ;
	default:
		return (1);
	}
	return (1);
}
