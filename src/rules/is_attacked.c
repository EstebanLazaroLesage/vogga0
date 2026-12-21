#include "rules.h"
#include "directions.h"

// 1 if a knight of the given letter is one jump away from square
static int	knight_attacks(t_board *board, int square, char knight)
{
	int	col;
	int	row;

	for (int i = 0; i < NB_KNIGHT_JUMPS; i++)
	{
		col = square % 8 + g_knight_jumps[i][0];
		row = square / 8 + g_knight_jumps[i][1];
		if (col >= 0 && col <= 7 && row >= 0 && row <= 7
			&& board->board[row * 8 + col] == knight)
			return (1);
	}
	return (0);
}

// 1 if the given king is next to square
static int	king_attacks(t_board *board, int square, char king)
{
	int	col;
	int	row;

	for (int i = 0; i < NB_KING_STEPS; i++)
	{
		col = square % 8 + g_king_steps[i][0];
		row = square / 8 + g_king_steps[i][1];
		if (col >= 0 && col <= 7 && row >= 0 && row <= 7
			&& board->board[row * 8 + col] == king)
			return (1);
	}
	return (0);
}

// a pawn attacks diagonally forward: look for it one rank behind square
// (below it for a white pawn)
static int	pawn_attacks(t_board *board, int square, int by_white)
{
	char	pawn;
	int		col;
	int		row;

	pawn = by_white ? 'P' : 'p';
	row = square / 8 + (by_white ? -1 : 1);
	if (row < 0 || row > 7)
		return (0);
	for (int delta_col = -1; delta_col <= 1; delta_col += 2)
	{
		col = square % 8 + delta_col;
		if (col >= 0 && col <= 7 && board->board[row * 8 + col] == pawn)
			return (1);
	}
	return (0);
}

// '.' if the edge is reached without meeting anything
static char	first_piece(t_board *board, int square, int delta_col,
		int delta_row)
{
	int	col;
	int	row;

	col = square % 8 + delta_col;
	row = square / 8 + delta_row;
	while (col >= 0 && col <= 7 && row >= 0 && row <= 7)
	{
		if (board->board[row * 8 + col] != '.')
			return (board->board[row * 8 + col]);
		col += delta_col;
		row += delta_row;
	}
	return ('.');
}

// diagonals -> bishop or queen, straight lines -> rook or queen
static int	slide_attacks(t_board *board, int square, int by_white)
{
	char	bishop;
	char	rook;
	char	queen;
	char	piece;

	bishop = by_white ? 'B' : 'b';
	rook = by_white ? 'R' : 'r';
	queen = by_white ? 'Q' : 'q';
	for (int i = 0; i < NB_DIAGONALS; i++)
	{
		piece = first_piece(board, square, g_diagonals[i][0], g_diagonals[i][1]);
		if (piece == bishop || piece == queen)
			return (1);
	}
	for (int i = 0; i < NB_LINES; i++)
	{
		piece = first_piece(board, square, g_lines[i][0], g_lines[i][1]);
		if (piece == rook || piece == queen)
			return (1);
	}
	return (0);
}

// 1 if a piece of that color attacks square, looking outwards from it
int	is_attacked(t_board *board, int square, int by_white)
{
	char	knight;

	knight = by_white ? 'N' : 'n';
	if (knight_attacks(board, square, knight))
		return (1);
	if (slide_attacks(board, square, by_white))
		return (1);
	if (king_attacks(board, square, by_white ? 'K' : 'k'))
		return (1);
	if (pawn_attacks(board, square, by_white))
		return (1);
	return (0);
}
