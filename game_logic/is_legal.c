#include "board.h"

int	legal(t_board *board, t_move move)
{
	switch (board->board[move.start])
	{
	case 'p':
	case 'P':
		return (pawn_move(board, move));
	case 'r':
	case 'R':
		return (rook_move(board, move));
	case 'b':
	case 'B':
		return (bishop_move(board, move));
	case 'n':
	case 'N':
		return (knight_move(board, move));
	case 'q':
	case 'Q':
		return (queen_move(board, move));
	case 'k':
	case 'K':
		return (king_move(board, move));
	default:
		return (1);
	}
}

// move.start / move.end = indices des cases de depart / d'arrivee
int	is_legal(t_board *board, t_move move)
{
	if (move.start == move.end)
		return (0);
	else if (board->board[move.start] == '.')
		return (0);
	else if (tolower(board->board[move.end]) == 'k')
		return (0);
	else if (board->board[move.end] != '.'
		&& !!isupper(board->board[move.end])
		== !!isupper(board->board[move.start]))
		return (0);
	else if (!!isupper(board->board[move.start]) != (board->turn % 2 == 0))
		return (0);
	else if (is_pinned(board, move))
		return (0);
	else if (is_check(board, move))
		return (0);
	else if (legal(board, move))
		return (0);
	return (1);
}
