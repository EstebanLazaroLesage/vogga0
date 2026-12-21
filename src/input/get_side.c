#include "input.h"

// redemande jusqu'a une reponse valide
int	get_side(void)
{
	char	line[16];

	while (1)
	{
		printf("Which color do you want to play? (w = white, b = black): ");
		fflush(stdout);
		if (!read_line(line, sizeof(line)))
			return (MOVE_EOF);
		if (!strcmp(line, "w") || !strcmp(line, "white"))
			return (WHITE);
		if (!strcmp(line, "b") || !strcmp(line, "black"))
			return (BLACK);
	}
}
