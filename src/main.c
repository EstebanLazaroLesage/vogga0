#include "game.h"
#include "input.h"

// -1 if the argument is not recognized, MOVE_EOF on Ctrl-D
static int	choose_side(int argc, char **argv)
{
	if (argc < 2)
		return (get_side());
	if (!strcmp(argv[1], "white"))
		return (WHITE);
	if (!strcmp(argv[1], "black"))
		return (BLACK);
	return (-1);
}

// ./vogga0 [white | black]; without an argument, the side is asked for
int	main(int argc, char **argv)
{
	t_board	board;
	int		human_side;

	human_side = choose_side(argc, argv);
	if (human_side == MOVE_EOF)
	{
		printf("\n");
		return (0);
	}
	if (argc > 2 || human_side == -1)
	{
		fprintf(stderr, "usage: %s [white | black]\n", argv[0]);
		return (1);
	}
	init_board(&board);
	game_loop(&board, human_side);
	return (0);
}
