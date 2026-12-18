#include "board.h"

// convertit une case "<colonne><rangee>" (ex: "e2") en indice dans board->board
// (rangee 1 = indices 0..7, colonne a = 0), -1 si la case est invalide
static int	square_to_index(const char *sq)
{
	if (sq[0] < 'a' || sq[0] > 'h' || sq[1] < '1' || sq[1] > '8')
		return (-1);
	return ((sq[1] - '1') * 8 + (sq[0] - 'a'));
}

// ma notation: char<pos_depart>char<pos_arrivee> ex: "e2e4"
// retourne le coup avec start/end = indices des cases, -1/-1 si invalide
t_move	get_move(void)
{
	char	ligne[16];
	int		len;
	int		c;
	t_move	move;
	t_move	invalid;

	invalid.start = -1;
	invalid.end = -1;
	invalid.col_start = -1;
	invalid.row_start = -1;
	invalid.col_end = -1;
	invalid.row_end = -1;
	printf("Enter move \"<start><end>\": ");
	fflush(stdout);
	if (!fgets(ligne, sizeof(ligne), stdin))
		return (invalid);
	len = strlen(ligne);
	if (len > 0 && ligne[len - 1] != '\n')
	{
		while ((c = getchar()) != '\n' && c != EOF)
			;
		return (invalid);
	}
	if (len > 0)
		ligne[--len] = '\0';
	if (len != 4)
		return (invalid);
	move.start = square_to_index(ligne);
	move.end = square_to_index(ligne + 2);
	if (move.start < 0 || move.end < 0)
		return (invalid);
	move.col_start = move.start % 8;
	move.row_start = move.start / 8;
	move.col_end = move.end % 8;
	move.row_end = move.end / 8;
	return (move);
}
