#include "directions.h"
#include "rules.h"

// Each generator proposes squares, try_square checks and adds them

// ignores the move if list is full (should never happen)
static void	add_move(t_move_list *list, t_move move)
{
	if (list->count >= MAX_MOVES)
		return ;
	list->moves[list->count] = move;
	list->count++;
}

// adds from -> (col, row) if it is on the board and legal.
// 1 if the square is on the board and empty: a sliding piece can keep going
static int	try_square(t_board *board, t_move_list *list, int from, int col,
		int row)
{
	t_move	move;
	int		to;

	if (col < 0 || col > 7 || row < 0 || row > 7)
		return (0);
	to = row * 8 + col;
	move = make_move(from, to);
	if (is_legal(board, move))
		add_move(list, move);
	return (board->board[to] == '.');
}

// the 8 knight jumps from from
static void	gen_knight_moves(t_board *board, t_move_list *list, int from)
{
	int	col;
	int	row;

	col = from % 8;
	row = from / 8;
	for (int i = 0; i < NB_KNIGHT_JUMPS; i++)
		try_square(board, list, from, col + g_knight_jumps[i][0],
			row + g_knight_jumps[i][1]);
}

// from e1 / e8, also proposes castling (king_move decides)
static void	gen_king_moves(t_board *board, t_move_list *list, int from)
{
	int	col;
	int	row;

	col = from % 8;
	row = from / 8;
	for (int i = 0; i < NB_KING_STEPS; i++)
		try_square(board, list, from, col + g_king_steps[i][0],
			row + g_king_steps[i][1]);
	// castling: 2 files towards h or towards a, from e1 / e8 only
	if (from == 4 || from == 60)
	{
		try_square(board, list, from, col + 2, row);
		try_square(board, list, from, col - 2, row);
	}
}

// moves in each direction while the square is empty; the first occupied
// square is tried (capture), then it stops
static void	gen_slide_moves(t_board *board, t_move_list *list, int from,
		const int dirs[][2], int nb_dirs)
{
	int	col;
	int	row;

	for (int i = 0; i < nb_dirs; i++)
	{
		col = from % 8 + dirs[i][0];
		row = from / 8 + dirs[i][1];
		while (try_square(board, list, from, col, row))
		{
			col += dirs[i][0];
			row += dirs[i][1];
		}
	}
}

// single and double push, and both diagonal captures (en passant included)
static void	gen_pawn_moves(t_board *board, t_move_list *list, int from)
{
	int	col;
	int	row;
	int	dir;

	col = from % 8;
	row = from / 8;
	dir = !!isupper(board->board[from]) ? 1 : -1;
	try_square(board, list, from, col, row + 1 * dir);
	try_square(board, list, from, col, row + 2 * dir);
	try_square(board, list, from, col + 1 * dir, row + 1 * dir);
	try_square(board, list, from, col - 1 * dir, row + 1 * dir);
}

// all legal moves of the side to move, in list
void	gen_legal_moves(t_board *board, t_move_list *list)
{
	list->count = 0;
	for (int i = 0; i < 64; i++)
	{
		if (!(board->turn % 2) != !!isupper(board->board[i]))
			continue ;
		switch (tolower(board->board[i]))
		{
		case 'n':
			gen_knight_moves(board, list, i);
			break ;
		case 'b':
			gen_slide_moves(board, list, i, g_diagonals, NB_DIAGONALS);
			break ;
		case 'r':
			gen_slide_moves(board, list, i, g_lines, NB_LINES);
			break ;
		case 'q':
			gen_slide_moves(board, list, i, g_diagonals, NB_DIAGONALS);
			gen_slide_moves(board, list, i, g_lines, NB_LINES);
			break ;
		case 'p':
			gen_pawn_moves(board, list, i);
			break ;
		case 'k':
			gen_king_moves(board, list, i);
			break ;
		default:
			break ;
		}
	}
}
