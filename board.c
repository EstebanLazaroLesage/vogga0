#include "board.h"

int	main(void)
{
	t_board	*board;

	board = malloc(sizeof(t_board));
	if (!board || !init_board(board))
		return (1);
	game_loop(board);
	return (free(board), 0);
}
