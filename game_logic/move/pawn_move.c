#include "board.h"

int	is_diagonal_step(t_move move, int dir)
{
	return (((move.end - move.start) == 7 * dir || (move.end - move.start) == 9
			* dir) && abs(move.end % 8 - move.start % 8) == 1);
}

int	is_valid_double_push(t_board *board, t_move move, int dir)
{
	return ((move.end - move.start) == 16 * dir && ((dir == 1 && move.start >= 8
				&& move.start <= 15) || (dir == -1 && move.start >= 48
				&& move.start <= 55)) && board->board[move.start + 8
		* dir] == '.' && board->board[move.end] == '.');
}

int	is_en_passant(t_board *board, t_move move, int dir)
{
	return (board->en_passant != -1 && is_diagonal_step(move, dir)
		&& move.end == board->en_passant);
}

// meme convention que is_pinned / is_check : 0 = ok, 1 = coup interdit
int	pawn_move(t_board *board, t_move move)
{
	int	dir;

	dir = isupper(board->board[move.start]) ? 1 : -1;
	if (tolower(board->board[move.start]) != 'p')
		return (1);
	if (is_diagonal_step(move, dir))
	{
		if (board->board[move.end] != '.'
			&& !!isupper(board->board[move.end]) != (dir == 1))
			return (0);
	}
	if (is_en_passant(board, move, dir))
	{
		board->board[board->en_passant - 8 * dir] = '.';
		return (0);
	}
	if (board->board[move.end] == '.' && (move.end - move.start) == 8 * dir)
		return (0);
	if (is_valid_double_push(board, move, dir))
		return (0);
	return (1);
}
