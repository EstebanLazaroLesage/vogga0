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
// retourne <indice_depart><indice_arrivee> sur deux chiffres
int	get_move(void)
{
	char	ligne[16];
	int		len;
	int		start;
	int		end;
		int c;

	printf("Enter move \"<start><end>\": ");
	fflush(stdout);
	if (!fgets(ligne, sizeof(ligne), stdin))
		return (-1);
	len = strlen(ligne);
	if (len > 0 && ligne[len - 1] != '\n')
	{
		while ((c = getchar()) != '\n' && c != EOF)
			;
		return (-1);
	}
	if (len > 0)
		ligne[--len] = '\0';
	if (len != 4)
		return (-1);
	start = square_to_index(ligne);
	end = square_to_index(ligne + 2);
	if (start < 0 || end < 0)
		return (-1);
	return (start * 100 + end);
}
