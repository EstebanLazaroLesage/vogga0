// Deplacements des pieces, partages par is_attacked et le generateur de coups.
// Chaque entree est un pas en (ecart de colonne, ecart de rangee) : on avance
// en colonne / rangee et on s'arrete si l'une sort de 0..7, pour ne jamais
// deborder du plateau (h1 + 1 != a2).
// static : chaque .c qui inclut ce fichier a sa propre copie, sinon l'edition
// des liens echoue (double definition) des que deux .c l'incluent.

#ifndef DIRECTIONS_H
# define DIRECTIONS_H

# define NB_KNIGHT_JUMPS	8
# define NB_KING_STEPS		8
# define NB_DIAGONALS		4
# define NB_LINES			4

// cavalier : les 8 sauts en L
static const int	g_knight_jumps[NB_KNIGHT_JUMPS][2] = {
	{1, 2}, {2, 1}, {2, -1}, {1, -2}, {-1, -2}, {-2, -1}, {-2, 1}, {-1, 2}};

// roi : les 8 cases voisines
static const int	g_king_steps[NB_KING_STEPS][2] = {
	{1, 0}, {1, 1}, {0, 1}, {-1, 1}, {-1, 0}, {-1, -1}, {0, -1}, {1, -1}};

// fou (et dame) : les 4 diagonales, a repeter case par case
static const int	g_diagonals[NB_DIAGONALS][2] = {
	{1, 1}, {1, -1}, {-1, 1}, {-1, -1}};

// tour (et dame) : les 4 lignes droites, a repeter case par case
static const int	g_lines[NB_LINES][2] = {
	{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

#endif
