#include "board.h"

// renvoie -1 si num < 0, 0 si num == 0, 1 si num > 0
int	get_sign(int num)
{
	return ((num > 0) - (num < 0));
}

// fait glisser la piece case par case de start vers end (tour, fou, dame) :
// 0 si toutes les cases entre les deux sont vides, 1 si une piece bloque.
// La case d arrivee n est pas testee (la prise est geree par is_legal).
int	slide_move(t_board *board, t_move move)
{
	int	step;

	step = get_sign(move.delta_row) * 8 + get_sign(move.delta_col);
	move.start += step;
	while (move.start != move.end)
	{
		if (board->board[move.start] != '.')
			return (1);
		move.start += step;
	}
	return (0);
}
