// Piece movements, shared by is_attacked and the move generator.
// Each entry is a step as (file offset, rank offset): moves are computed in
// files / ranks and stop when either leaves 0..7, so they never wrap around
// the board (h1 + 1 != a2).
// static: each .c that includes this file gets its own copy, otherwise linking
// fails (multiple definition) as soon as two .c files include it.

#ifndef DIRECTIONS_H
# define DIRECTIONS_H

# define NB_KNIGHT_JUMPS	8
# define NB_KING_STEPS		8
# define NB_DIAGONALS		4
# define NB_LINES			4

// knight: the 8 L-shaped jumps
static const int	g_knight_jumps[NB_KNIGHT_JUMPS][2] = {
	{1, 2}, {2, 1}, {2, -1}, {1, -2}, {-1, -2}, {-2, -1}, {-2, 1}, {-1, 2}};

// king: the 8 neighboring squares
static const int	g_king_steps[NB_KING_STEPS][2] = {
	{1, 0}, {1, 1}, {0, 1}, {-1, 1}, {-1, 0}, {-1, -1}, {0, -1}, {1, -1}};

// bishop (and queen): the 4 diagonals, repeated square by square
static const int	g_diagonals[NB_DIAGONALS][2] = {
	{1, 1}, {1, -1}, {-1, 1}, {-1, -1}};

// rook (and queen): the 4 straight lines, repeated square by square
static const int	g_lines[NB_LINES][2] = {
	{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

#endif
