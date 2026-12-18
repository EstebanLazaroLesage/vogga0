#include "board.h"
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

// Pousse le contenu visible dans l'historique du terminal (scrollback) au lieu
// de l'effacer : l'ecran ne montre que la position courante, les coups
// precedents restent accessibles en remontant a la molette.
// Depuis la ligne r du curseur, `rows` sauts de ligne font defiler exactement
// les r lignes deja ecrites, puis on revient en haut a gauche.
static void	scroll_away(void)
{
	struct winsize	ws;
	int				rows;

	if (!isatty(STDOUT_FILENO))
		return ;
	rows = 24;
	if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_row > 0)
		rows = ws.ws_row;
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

static int	sprite_px(const char **sprite, int y, int x)
{
	y -= 1;
	if (!sprite || y < 0 || y >= SPR_H)
		return (0);
	return (sprite[y][x] == '#');
}

// une ligne de terminal d'une case : 2 pixels verticaux par caractere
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

// a1 est une case sombre : (rang + colonne) pair = sombre
void	print_board(t_board *board)
{
	char	piece;

	scroll_away();
	printf("\n");
	for (int rank = 7; rank >= 0; rank--)
	{
		for (int line = 0; line < SQ_H; line++)
		{
			if (line == SQ_H / 2)
				printf("  %d ", rank + 1);
			else
				printf("    ");
			for (int file = 0; file < 8; file++)
			{
				piece = board->board[rank * 8 + file];
				printf("%s%s", (rank + file) % 2 == 0 ? SQ_DARK : SQ_LIGHT,
					isupper(piece) ? FG_WHITE : FG_BLACK);
				print_square_line(piece_sprite(piece), line);
				printf(RESET);
			}
			printf("\n");
		}
	}
	printf("    ");
	for (int file = 0; file < 8; file++)
		printf("%*s%c%*s", SQ_W / 2, "", 'a' + file, SQ_W - SQ_W / 2 - 1, "");
	printf("\n");
	if (board->turn % 2 == 0)
		printf("\n  Trait aux blancs\n");
	else
		printf("\n  Trait aux noirs\n");
}
