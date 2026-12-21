#include "directions.h"
#include "rules.h"

// Chaque generateur propose des cases, try_square verifie et ajoute

// ignore le coup si list est pleine (ne devrait jamais arriver)
static void	add_move(t_move_list *list, t_move move)
{
	if (list->count >= MAX_MOVES)
		return ;
	list->moves[list->count] = move;
	list->count++;
}

// ajoute from -> (col, row) s'il est dans le plateau et legal.
// 1 si la case est dans le plateau et vide : une piece qui glisse peut continuer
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

// depuis e1 / e8, propose aussi les roques (king_move tranche)
static void	gen_king_moves(t_board *board, t_move_list *list, int from)
{
	int	col;
	int	row;

	col = from % 8;
	row = from / 8;
	for (int i = 0; i < NB_KING_STEPS; i++)
		try_square(board, list, from, col + g_king_steps[i][0],
			row + g_king_steps[i][1]);
	// roques : 2 colonnes vers h ou vers a, depuis e1 / e8 seulement
	if (from == 4 || from == 60)
	{
		try_square(board, list, from, col + 2, row);
		try_square(board, list, from, col - 2, row);
	}
}

// avance dans chaque direction tant que la case est vide ; la premiere case
// occupee est essayee (prise) puis on s'arrete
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
