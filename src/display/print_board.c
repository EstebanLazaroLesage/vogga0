#include "display.h"
#include "ai.h"
#include "rules.h"
#include <sys/ioctl.h>
#include <unistd.h>
#include <time.h>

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
// Hauteur : note des noirs + 8 rangees + lettres + note des blancs
// + ligne vide + ligne d'etat (trait, echec, mat ou pat) + ligne de stats,
// plus BELOW_H lignes ecrites ensuite par game_loop ("Wrong move" et
// l'invite de saisie du coup) qu'on garde visibles sous le plateau.
#define LABEL_W		4
#define LAYOUT_W		(LABEL_W + 8 * SQ_W)
#define LAYOUT_H		(1 + 8 * SQ_H + 1 + 1 + 3)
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

// Pieces prises, dans l'ordre "pnbrq" : nombre de chaque piece au depart,
// valeur en points pour le bilan materiel, et symbole affiche
static const char	*g_taken_order = "pnbrq";
static const int	g_start_count[5] = {8, 2, 2, 2, 1};
static const int	g_points[5] = {1, 3, 3, 5, 9};
static const char	*g_taken_glyph[5] = {"\u265F", "\u265E", "\u265D",
	"\u265C", "\u265B"};

// en points (sans le roi) ; count = nombre de pieces par type
static int	material(t_board *board, int white, int *count)
{
	const char	*found;
	char		piece;
	int			points;

	points = 0;
	for (int i = 0; i < 5; i++)
		count[i] = 0;
	for (int square = 0; square < 64; square++)
	{
		piece = board->board[square];
		if (piece == '.' || !!isupper(piece) != white)
			continue ;
		found = strchr(g_taken_order, tolower(piece));
		if (!found)
			continue ;
		count[found - g_taken_order]++;
		points += g_points[found - g_taken_order];
	}
	return (points);
}

// pieces qui manquent a l'adversaire, puis l'avance materielle : "  ♟♟♞ +4"
static void	print_taken(t_board *board, int white)
{
	int	mine[5];
	int	theirs[5];
	int	lead;

	lead = material(board, white, mine) - material(board, !white, theirs);
	printf("  ");
	for (int i = 0; i < 5; i++)
		for (int n = g_start_count[i] - theirs[i]; n > 0; n--)
			printf("%s", g_taken_glyph[i]);
	if (lead > 0)
		printf(" +%d", lead);
}

// "White: +3.20  ♟♞ +3", en entiers (centiemes de pion)
static void	print_eval(t_board *board, int white, int mx)
{
	char	sign;
	int		score;

	score = white ? evaluate_white(board) : -evaluate_white(board);
	sign = ' ';
	if (score > 0)
		sign = '+';
	else if (score < 0)
		sign = '-';
	printf("%*s%s: %c%d.%02d", mx + LABEL_W, "", white ? "White" : "Black",
		sign, abs(score) / 100, abs(score) % 100);
	print_taken(board, white);
	printf("\n");
}

// fin du dernier affichage des stats : debut du temps de l'IA
static struct timespec	g_mark;

static long	ms_since_mark(void)
{
	struct timespec	now;

	clock_gettime(CLOCK_MONOTONIC, &now);
	return ((now.tv_sec - g_mark.tv_sec) * 1000 + (now.tv_nsec
			- g_mark.tv_nsec) / 1000000);
}

static double	seconds_since(struct timespec *start)
{
	struct timespec	now;

	clock_gettime(CLOCK_MONOTONIC, &now);
	return ((now.tv_sec - start->tv_sec) + (now.tv_nsec - start->tv_nsec)
		/ 1e9);
}

// Vitesse PRESUMEE de l'IA (positions/s) : chronometre le travail d'une
// position de minimax, garde la meilleure de BENCH_RUNS mesures.
// SPEED_COEF : la plupart des vraies positions sont des feuilles de
// quiescence, plus rapides. Regle le 20/12/2026 sur un vrai comptage
// (~310 k/s, +-15 %, sans -O) : a re-regler si l'IA ou les flags changent
#define BENCH_RUNS	5
#define BENCH_MS	10
#define SPEED_COEF	1.6

static long	presumed_speed(t_board *board)
{
	struct timespec	start;
	t_move_list		list;
	t_board			copy;
	double			best;
	double			elapsed;
	long			count;

	best = 0;
	for (int run = 0; run < BENCH_RUNS; run++)
	{
		count = 0;
		clock_gettime(CLOCK_MONOTONIC, &start);
		do
		{
			mate(board, &list);
			order_moves(board, &list);
			copy = *board;
			play_move(&copy, list.moves[count % list.count]);
			evaluate_white(&copy);
			count++;
			elapsed = seconds_since(&start);
		} while (elapsed < BENCH_MS / 1000.0);
		if (count / elapsed > best)
			best = count / elapsed;
	}
	return ((long)(best * SPEED_COEF));
}

static void	add_ai_speed(char *text, int size, long ms, long per_sec)
{
	int	len;

	len = snprintf(text, size, "  |  AI: %ld.%02ld s", ms / 1000, ms % 1000
			/ 10);
	if (per_sec >= 1000000)
		snprintf(text + len, size - len, ", ~%ld.%ld M nodes/s", per_sec
			/ 1000000, per_sec % 1000000 / 100000);
	else if (per_sec >= 1000)
		snprintf(text + len, size - len, ", ~%ld k nodes/s", per_sec / 1000);
	else if (per_sec > 0)
		snprintf(text + len, size - len, ", ~%ld nodes/s", per_sec);
}

// le temps entre deux affichages est celui de l'IA si elle vient de jouer
// (turn a change et le dernier coup n'est pas celui de l'humain).
// La vitesse est mesuree juste avant sa recherche, hors de son temps
static void	print_stats(t_board *board, int flipped, int mx)
{
	static int	last_turn = -1;
	static long	ai_ms = -1;
	static long	speed = 0;
	static long	ai_speed = 0;
	t_move_list	list;
	char		text[128];
	long		ms;
	int			len;
	int			white_to_move;

	ms = ms_since_mark();
	white_to_move = board->turn % 2 == 0;
	if (last_turn != -1 && board->turn != last_turn && white_to_move != flipped)
	{
		ai_ms = ms;
		ai_speed = speed;
	}
	last_turn = board->turn;
	list.count = 0;
	gen_legal_moves(board, &list);
	len = snprintf(text, sizeof(text), "Move %d  |  %d legal moves",
			board->turn / 2 + 1, list.count);
	if (ai_ms >= 0)
		add_ai_speed(text + len, sizeof(text) - len, ai_ms, ai_speed);
	printf("%*s%s\n", mx + LABEL_W + margin(8 * SQ_W, strlen(text)), "",
		text);
	fflush(stdout);
	if (white_to_move == flipped && list.count > 0)
		speed = presumed_speed(board);
	clock_gettime(CLOCK_MONOTONIC, &g_mark);
}

static void	print_status(t_board *board, int mx)
{
	t_move_list		list;
	t_game_state	state;
	const char		*text;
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
	printf("\n%*s%s\n", mx + LABEL_W + margin(8 * SQ_W, strlen(text)), "",
		text);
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
	print_eval(board, flipped, mx);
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
	print_eval(board, !flipped, mx);
	print_status(board, mx);
	print_stats(board, flipped, mx);
}
