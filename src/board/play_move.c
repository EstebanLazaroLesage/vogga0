#include "board.h"

// kingside castling: rook h -> f; queenside castling: rook a -> d
static void	move_castle_rook(t_board *board, t_move move)
{
	int	rook_from;
	int	rook_to;

	if (move.delta_col > 0)
	{
		rook_from = move.start + 3;
		rook_to = move.start + 1;
	}
	else
	{
		rook_from = move.start - 4;
		rook_to = move.start - 1;
	}
	board->board[rook_to] = board->board[rook_from];
	board->board[rook_from] = '.';
}

// corner left or captured: no more castling on that side
static void	clear_corner_right(t_board *board, int square)
{
	if (square == 0)
		board->castle_white.long_castle = 0;
	else if (square == 7)
		board->castle_white.castle = 0;
	else if (square == 56)
		board->castle_black.long_castle = 0;
	else if (square == 63)
		board->castle_black.castle = 0;
}

// a king move removes both rights, a rook leaving or captured removes one
static void	update_castle_rights(t_board *board, char piece, t_move move)
{
	if (piece == 'K')
	{
		board->castle_white.castle = 0;
		board->castle_white.long_castle = 0;
	}
	else if (piece == 'k')
	{
		board->castle_black.castle = 0;
		board->castle_black.long_castle = 0;
	}
	clear_corner_right(board, move.start);
	clear_corner_right(board, move.end);
}

// does not check legality; always promotes to a queen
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
	if (tolower(piece) == 'p' && (move.end / 8 == 7 || move.end / 8 == 0))
		board->board[move.end] = isupper(piece) ? 'Q' : 'q';
	if (tolower(piece) == 'k' && abs(move.delta_col) == 2)
		move_castle_rook(board, move);
	update_castle_rights(board, piece, move);
	board->en_passant = -1;
	if (tolower(piece) == 'p' && abs(move.delta_row) == 2)
		board->en_passant = move.start + 8 * dir;
	if (piece == 'K')
		board->king_white = move.end;
	else if (piece == 'k')
		board->king_black = move.end;
	board->turn++;
}
