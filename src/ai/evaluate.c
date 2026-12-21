#include "ai.h"

// Tables de position (piece-square tables) : bonus ou malus en centiemes de
// pion selon la case de la piece. Valeurs de la "Simplified Evaluation
// Function" de Tomasz Michniewski (chessprogramming.org).
//
// ORIENTATION : ecrites comme un echiquier vu par les blancs, RANGEE 8 EN
// PREMIER (index 0 = a8, index 63 = h1). Notre plateau a a1 = 0, donc :
//   piece blanche en case i : lire la table a (7 - i / 8) * 8 + i % 8
//   piece noire   en case i : lire la table a i (miroir automatique)

static const int	g_pawn_table[64] = {0, 0, 0, 0, 0, 0, 0, 0, 50, 50, 50, 50,
		50, 50, 50, 50, 10, 10, 20, 30, 30, 20, 10, 10, 5, 5, 10, 25, 25, 10, 5,
		5, 0, 0, 0, 20, 20, 0, 0, 0, 5, -5, -10, 0, 0, -10, -5, 5, 5, 10, 10,
		-20, -20, 10, 10, 5, 0, 0, 0, 0, 0, 0, 0, 0};

static const int	g_knight_table[64] = {-50, -40, -30, -30, -30, -30, -40,
		-50, -40, -20, 0, 0, 0, 0, -20, -40, -30, 0, 10, 15, 15, 10, 0, -30,
		-30, 5, 15, 20, 20, 15, 5, -30, -30, 0, 15, 20, 20, 15, 0, -30, -30, 5,
		10, 15, 15, 10, 5, -30, -40, -20, 0, 5, 5, 0, -20, -40, -50, -40, -30,
		-30, -30, -30, -40, -50};

static const int	g_bishop_table[64] = {-20, -10, -10, -10, -10, -10, -10,
		-20, -10, 0, 0, 0, 0, 0, 0, -10, -10, 0, 5, 10, 10, 5, 0, -10, -10, 5,
		5, 10, 10, 5, 5, -10, -10, 0, 10, 10, 10, 10, 0, -10, -10, 10, 10, 10,
		10, 10, 10, -10, -10, 5, 0, 0, 0, 0, 5, -10, -20, -10, -10, -10, -10,
		-10, -10, -20};

static const int	g_rook_table[64] = {0, 0, 0, 0, 0, 0, 0, 0, 5, 10, 10, 10,
		10, 10, 10, 5, -5, 0, 0, 0, 0, 0, 0, -5, -5, 0, 0, 0, 0, 0, 0, -5, -5,
		0, 0, 0, 0, 0, 0, -5, -5, 0, 0, 0, 0, 0, 0, -5, -5, 0, 0, 0, 0, 0, 0,
		-5, 0, 0, 0, 5, 5, 0, 0, 0};

static const int	g_queen_table[64] = {-20, -10, -10, -5, -5, -10, -10, -20,
		-10, 0, 0, 0, 0, 0, 0, -10, -10, 0, 5, 5, 5, 5, 0, -10, -5, 0, 5, 5, 5,
		5, 0, -5, 0, 0, 5, 5, 5, 5, 0, -5, -10, 5, 5, 5, 5, 5, 0, -10, -10, 0,
		5, 0, 0, 0, 0, -10, -20, -10, -10, -5, -5, -10, -10, -20};

// roi en milieu de partie : a l'abri derriere ses pions (apres le roque)
static const int	g_king_middle_table[64] = {-30, -40, -40, -50, -50, -40,
		-40, -30, -30, -40, -40, -50, -50, -40, -40, -30, -30, -40, -40, -50,
		-50, -40, -40, -30, -30, -40, -40, -50, -50, -40, -40, -30, -20, -30,
		-30, -40, -40, -30, -30, -20, -10, -20, -20, -20, -20, -20, -20, -10,
		20, 20, 0, 0, 0, 0, 20, 20, 20, 30, 10, 0, 0, 10, 30, 20};

// roi en finale : vient au centre
static const int	g_king_end_table[64] = {-50, -40, -30, -20, -20, -30, -40,
		-50, -30, -20, -10, 0, 0, -10, -20, -30, -30, -10, 20, 30, 30, 20, -10,
		-30, -30, -10, 30, 40, 40, 30, -10, -30, -30, -10, 30, 40, 40, 30, -10,
		-30, -30, -10, 20, 30, 30, 20, -10, -30, -30, -30, 0, 0, 0, 0, -30, -30,
		-50, -30, -30, -30, -30, -30, -30, -50};

// pieces qui decident si on est en finale, pour un camp
typedef struct s_material
{
	int				queens;
	int				rooks;
	int				minors;
}					t_material;

// case a lire dans une table : retournee pour une piece blanche
static int	table_square(char piece, int square)
{
	if (isupper(piece))
		return ((7 - square / 8) * 8 + square % 8);
	return (square);
}

// valeur + bonus de case ; 0 pour le roi, note a part selon la phase
static int	piece_value(char piece, int square)
{
	int	sq;

	sq = table_square(piece, square);
	switch (tolower(piece))
	{
	case 'p':
		return (PAWN_VALUE + g_pawn_table[sq]);
	case 'n':
		return (KNIGHT_VALUE + g_knight_table[sq]);
	case 'b':
		return (BISHOP_VALUE + g_bishop_table[sq]);
	case 'r':
		return (ROOK_VALUE + g_rook_table[sq]);
	case 'q':
		return (QUEEN_VALUE + g_queen_table[sq]);
	default:
		return (0);
	}
}

static void	count_piece(t_material *material, char piece)
{
	piece = tolower(piece);
	if (piece == 'q')
		material->queens++;
	else if (piece == 'r')
		material->rooks++;
	else if (piece == 'n' || piece == 'b')
		material->minors++;
}

// finale : chaque camp sans dame, ou dame sans tour et avec au plus une
// piece mineure
static int	is_endgame(t_material white, t_material black)
{
	int	white_ok;
	int	black_ok;

	white_ok = white.queens == 0 || (white.rooks == 0 && white.minors <= 1);
	black_ok = black.queens == 0 || (black.rooks == 0 && black.minors <= 1);
	return (white_ok && black_ok);
}

// rois notes apres la boucle : leur table depend du materiel compte
int	evaluate_white(t_board *board)
{
	const int	*king_table;
	t_material	white;
	t_material	black;
	int			output;

	white = (t_material){0, 0, 0};
	black = (t_material){0, 0, 0};
	output = 0;
	for (int i = 0; i < 64; i++)
	{
		if (board->board[i] == '.')
			continue ;
		if (isupper(board->board[i]))
		{
			output += piece_value(board->board[i], i);
			count_piece(&white, board->board[i]);
		}
		else
		{
			output -= piece_value(board->board[i], i);
			count_piece(&black, board->board[i]);
		}
	}
	king_table = g_king_middle_table;
	if (is_endgame(white, black))
		king_table = g_king_end_table;
	output += king_table[table_square('K', board->king_white)];
	output -= king_table[table_square('k', board->king_black)];
	return (output);
}
