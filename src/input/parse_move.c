#include "input.h"

// "e2" -> 12, MOVE_INVALID si la case est invalide
static int	square_to_index(const char *sq)
{
	if (sq[0] < 'a' || sq[0] > 'h' || sq[1] < '1' || sq[1] > '8')
		return (MOVE_INVALID);
	return ((sq[1] - '1') * 8 + (sq[0] - 'a'));
}

// start = MOVE_INVALID si la saisie est invalide, MOVE_EOF sur Ctrl-D
t_move	get_move(void)
{
	char	line[16];
	int		start;
	int		end;

	printf("Enter move \"<start><end>\": ");
	fflush(stdout);
	if (!read_line(line, sizeof(line)))
		return (make_move(MOVE_EOF, MOVE_EOF));
	if (strlen(line) != 4)
		return (make_move(MOVE_INVALID, MOVE_INVALID));
	start = square_to_index(line);
	end = square_to_index(line + 2);
	if (start == MOVE_INVALID || end == MOVE_INVALID)
		return (make_move(MOVE_INVALID, MOVE_INVALID));
	return (make_move(start, end));
}
