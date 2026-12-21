#include "display.h"
#include "rules.h"
#include <sys/ioctl.h>
#include <unistd.h>

// Pieces drawn in pixel art: 7 pixels wide by 6 pixels high.
// Each character shows 2 vertical pixels using half-blocks
// (upper, lower, full); the piece color comes from the text color (fg).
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

// sprite of a piece, NULL for an empty square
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

// Mid-tone squares (luminance ~0.13 and ~0.27): white pieces (pure white)
// and black pieces (pure black) both contrast on every square, which keeps
// the glyphs readable even with a small font.
#define SQ_DARK		"\033[48;2;125;100;72m"
#define SQ_LIGHT	"\033[48;2;168;142;106m"
#define FG_WHITE	"\033[1;38;2;255;255;255m"
#define FG_BLACK	"\033[1;38;2;0;0;0m"
#define RESET		"\033[0m"

// 0 / 0 if the output is not a terminal: no centering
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

// pushes the screen into the scrollback instead of clearing it: previous
// positions stay visible when scrolling up
static void	scroll_away(int rows)
{
	if (rows <= 0)
		return ;
	for (int i = 0; i < rows; i++)
		putchar('\n');
	printf("\033[H");
}

// Square size: SQ_H lines = 2 * SQ_H pixels high, the sprite is centered
// with SQ_PAD_X columns of margin on the left and right and one pixel of
// margin at the top and bottom. A terminal cell is about twice as tall as
// it is wide, so 9x4 gives roughly square squares.
#define SQ_H		4
#define SQ_PAD_X	1
#define SQ_W		(SPR_W + 2 * SQ_PAD_X)

// Size of the display, used to center it in the terminal.
// Width: 4 columns for the rank number + 8 squares.
// Height: 8 ranks + file letters + empty line + status line (move number,
// side to move, check, checkmate or stalemate), plus BELOW_H lines printed
// afterwards by game_loop ("Wrong move" and the move prompt), kept visible
// under the board.
#define LABEL_W		4
#define LAYOUT_W		(LABEL_W + 8 * SQ_W)
#define LAYOUT_H		(8 * SQ_H + 1 + 2)
#define BELOW_H		2

// 1 if pixel (x, y) of the square is lit; row 0 is the top margin
static int	sprite_px(const char **sprite, int y, int x)
{
	y -= 1;
	if (!sprite || y < 0 || y >= SPR_H)
		return (0);
	return (sprite[y][x] == '#');
}

// 2 vertical pixels per character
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

// left or top margin to center used inside available, 0 if it does not fit
static int	margin(int available, int used)
{
	if (available <= used)
		return (0);
	return ((available - used) / 2);
}

// status line: move number, side to move, check, checkmate or stalemate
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

// (rank + file) even = dark square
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
