#include "input.h"

// without the '\n'; a line that is too long is drained and the rest discarded
int	read_line(char *line, int size)
{
	int	len;
	int	c;

	if (!fgets(line, size, stdin))
		return (0);
	len = strlen(line);
	if (len > 0 && line[len - 1] == '\n')
		line[len - 1] = '\0';
	else if (len == size - 1)
	{
		while ((c = getchar()) != '\n' && c != EOF)
			;
		line[0] = '\0';
	}
	return (1);
}
