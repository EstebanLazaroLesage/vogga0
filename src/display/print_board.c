#include "display.h"
#include "rules.h"
#include <sys/ioctl.h>
#include <unistd.h>

// Pieces dessinees en pixel art : 7 pixels de large sur 6 de haut.
// Chaque caractere affiche 2 pixels verticaux grace aux demi-blocs
// (haut, bas, plein), la couleur de la piece vient du texte (fg).
#define SPR_W	7
#define SPR_H	6

static const char	*g_sprites[6][SPR_H] = {
	{".......", "..###..", "..###..", "...#...", "..###..", ".#####."},
	{"..##.#.", ".######", "##.####", "...####", "..#####", "#######"},
	{"...#...", "..###..", ".##.##.", ".#####.", "..###..", "#######"},
	{"#.#.#.#", "#######", ".#####.", ".#####.", ".#####.", "#######"},
	{"#.#.#.#", "#######", ".#####.", "..###..", ".#####.", "#######"},
	{"...#...", "..###..", "...#...", ".#####.", "..###..", "#######"},
};

static const char	**piece_sprite(char piece)
{
	const char	*order = "pnbrqk";
	const char	*found;

	if (piece == '\0' || piece == '.')
		return (NULL);
	found = strchr(order, tolower(piece));
	if (!found)
		return (NULL);
	return (g_sprites[found - order]);
}

// Cases en tons moyens (luminance ~0.13 et ~0.27) : les pieces blanches
// (blanc pur) et noires (noir pur) contrastent toutes deux sur chaque case,
// ce qui garde les glyphes lisibles meme avec une petite police.
#define SQ_DARK		"\033[48;2;125;100;72m"
#define SQ_LIGHT	"\033[48;2;168;142;106m"
#define FG_WHITE	"\033[1;38;2;255;255;255m"
#define FG_BLACK	"\033[1;38;2;0;0;0m"
#define RESET		"\033[0m"

// 0 / 0 si la sortie n'est pas un terminal : pas de centrage
static void	term_size(int *rows, int *cols)
{
	struct winsize	ws;

	*rows = 0;
	*cols = 0;
	if (!isatty(STDOUT_FILENO))
		return ;
	*rows = 24;
	*cols = 80;
	if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) != 0)
		return ;
	if (ws.ws_row > 0)
		*rows = ws.ws_row;
	if (ws.ws_col > 0)
		*cols = ws.ws_col;
}

// pousse l'ecran dans l'historique au lieu de l'effacer : les positions
// precedentes restent visibles en remontant
static void	scroll_away(int rows)
{
	if (rows <= 0)
		return ;
	for (int i = 0; i < rows; i++)
		putchar('\n');
	printf("\033[H");
}

// Taille d'une case : SQ_H lignes = 2 * SQ_H pixels de haut, le sprite est
// centre avec SQ_PAD_X colonnes de marge a gauche et a droite et un pixel
// de marge en haut et en bas. Une cellule de terminal est environ deux fois
// plus haute que large, donc 9x4 donne des cases a peu pres carrees.
#define SQ_H		4
#define SQ_PAD_X	1
#define SQ_W		(SPR_W + 2 * SQ_PAD_X)

// Encombrement de l'affichage, pour le centrer dans le terminal.
// Largeur : 4 colonnes pour le numero de rangee + 8 cases.
// Hauteur : 8 rangees + lettres + ligne vide + ligne d'etat
// (numero du coup, trait, echec, mat ou pat), plus BELOW_H lignes ecrites ensuite par game_loop ("Wrong move" et
// l'invite de saisie du coup) qu'on garde visibles sous le plateau.
#define LABEL_W		4
#define LAYOUT_W		(LABEL_W + 8 * SQ_W)
#define LAYOUT_H		(8 * SQ_H + 1 + 2)
#define BELOW_H		2

static int	sprite_px(const char **sprite, int y, int x)
{
	y -= 1;
	if (!sprite || y < 0 || y >= SPR_H)
		return (0);
	return (sprite[y][x] == '#');
}

// 2 pixels verticaux par caractere
static void	print_square_line(const char **sprite, int line)
{
	int	top;
	int	bottom;

	printf("%*s", SQ_PAD_X, "");
	for (int x = 0; x < SPR_W; x++)
	{
		top = sprite_px(sprite, 2 * line, x);
		bottom = sprite_px(sprite, 2 * line + 1, x);
		if (top && bottom)
			printf("\u2588");
		else if (top)
			printf("\u2580");
		else if (bottom)
			printf("\u2584");
		else
			printf(" ");
	}
	printf("%*s", SQ_PAD_X, "");
}

static int	margin(int available, int used)
{
	if (available <= used)
		return (0);
	return ((available - used) / 2);
}

static void	print_status(t_board *board, int mx)
{
	t_move_list		list;
	t_game_state	state;
	const char		*text;
	char			line[64];
	int				white_to_move;
	int				king;

	white_to_move = !(board->turn % 2);
	king = white_to_move ? board->king_white : board->king_black;
	state = mate(board, &list);
	if (state == CHECKMATE && white_to_move)
		text = "Checkmate: black wins";
	else if (state == CHECKMATE)
		text = "Checkmate: white wins";
	else if (state == STALEMATE)
		text = "Stalemate: draw";
	else if (is_attacked(board, king, !white_to_move))
		text = white_to_move ? "White to move: check!"
			: "Black to move: check!";
	else
		text = white_to_move ? "White to move" : "Black to move";
	snprintf(line, sizeof(line), "Move %d  |  %s", board->turn / 2 + 1, text);
	printf("\n%*s%s\n", mx + LABEL_W + margin(8 * SQ_W, strlen(line)), "",
		line);
	fflush(stdout);
}

// (rang + colonne) pair = case sombre
void	print_board(t_board *board, int flipped)
{
	char	piece;
	int		rows;
	int		cols;
	int		mx;
	int		rank;
	int		file;

	term_size(&rows, &cols);
	scroll_away(rows);
	mx = margin(cols, LAYOUT_W);
	for (int i = margin(rows, LAYOUT_H + BELOW_H); i > 0; i--)
		putchar('\n');
	for (int row = 0; row < 8; row++)
	{
		rank = flipped ? row : 7 - row;
		for (int line = 0; line < SQ_H; line++)
		{
			printf("%*s", mx, "");
			if (line == SQ_H / 2)
				printf("  %d ", rank + 1);
			else
				printf("    ");
			for (int col = 0; col < 8; col++)
			{
				file = flipped ? 7 - col : col;
				piece = board->board[rank * 8 + file];
				printf("%s%s", (rank + file) % 2 == 0 ? SQ_DARK : SQ_LIGHT,
					isupper(piece) ? FG_WHITE : FG_BLACK);
				print_square_line(piece_sprite(piece), line);
				printf(RESET);
			}
			printf("\n");
		}
	}
	printf("%*s", mx + LABEL_W, "");
	for (int col = 0; col < 8; col++)
		printf("%*s%c%*s", SQ_W / 2, "", flipped ? 'h' - col : 'a' + col,
			SQ_W - SQ_W / 2 - 1, "");
	printf("\n");
	print_status(board, mx);
}
