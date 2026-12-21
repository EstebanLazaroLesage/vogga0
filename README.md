# vogga0

A chess engine I wrote from scratch in C, that you play against in the
terminal.

Every rule is written by hand: how each piece moves, check, pins, castling, en
passant, checkmate and stalemate. On top of that sits an AI that looks 6 moves
ahead with minimax and alpha-beta pruning. Everything uses only the C standard
library and POSIX.

```sh
make && ./vogga0 white
```

## Table of contents

- [Quick start](#quick-start)
- [How the project came together](#how-the-project-came-together)
- [Design choices](#design-choices)
- [The AI](#the-ai)
- [Strength](#strength)
- [The display](#the-display)
- [Project structure](#project-structure)
- [What's missing](#whats-missing)
- [Resources](#resources)

## Quick start

You need `cc`, `make` and a terminal with UTF-8 and true-color support (macOS
or Linux).

```sh
git clone https://github.com/EstebanLazaroLesage/vogga0.git
cd vogga0
make
./vogga0          # asks which side you want to play
./vogga0 black    # or pick it directly
```

Type a move as its start square followed by its end square: `e2e4`, `g1f3`. To
castle, move the king two squares (`e1g1`, `e1c1`). Pawns promote to a queen.
`Ctrl-D` quits.

`make f` builds with `-Wall -Wextra -Werror`, `make re` rebuilds from scratch,
and `make test` rebuilds then starts a game.

## How the project came together

This is my first chess engine, and I didn't know how one is put together. I
used AI as a guide to understand the architecture: how to represent the board,
how to separate the rules from the search, how minimax, alpha-beta and
quiescence fit together. It helped me find my way; the engine itself is the
result of my own work. The one exception is the terminal display: it's not the
part that interested me, so I delegated it to AI and kept my focus on the rules and
the AI.

I built the engine in layers, each one standing on the one before. It explains a good part of the architecture.

1. **Reading a move.** First, turning `e2e4` into two square indices.
2. **Moving each piece.** One file per piece, each answering a single
   question: "can this piece go from here to there?" Knight, king, pawn (en
   passant included), then the sliding pieces, which share the same "is
   anything in the way?" function.
3. **Legal moves.** A piece being able to move somewhere doesn't make the
   move legal. This is where check and pins come in, and where I changed my
   mind (see [below](#play-the-move-then-look)).
4. **Attacked squares.** One function answers "is this square attacked by this
   side?". Check, castling and checkmate all rely on it.
5. **Move generation and end of game.** Listing every legal move in a
   position. Once that exists, checkmate and stalemate come almost for free.
6. **The AI.** Once the engine can list legal moves and play them, searching
   is "just" trying them all, recursively.
7. **The display.** Pixel-art pieces in the terminal, to make playing
   pleasant.

## Design choices

### A board you can copy

The whole position fits in a single struct, with no pointers:

```c
typedef struct s_board
{
	char		board[64];      // '.' empty, uppercase white, lowercase black
	t_castle	castle_white;
	t_castle	castle_black;
	int			turn;           // even: white to move
	int			en_passant;     // target square, -1 if none
	int			check;
	int			king_white;
	int			king_black;
}				t_board;
```

That's deliberate. Copying a position is one assignment, `copy = *board`, and
that one line drives the rest of the design: to test a move, I play it on a
copy. To search, I play each move on a copy and throw it away. No "undo move"
function to write, no state to restore, nothing to free.

It wasn't like that at first: the castling rights were allocated with
`malloc`. A copy then shared the same rights as the original, they had to be
initialized and freed, and a leak was waiting to happen. Moving them into the
struct got rid of all of that at once.

### Readable rather than fast

Serious engines use bitboards: one 64-bit integer per piece type, with moves
computed through bit operations. It's much faster, but much harder to read
and debug. I chose a `char[64]` instead, where each square holds the letter of
its piece:

```
RNBQKBNRPPPPPPPP................................pppppppprnbqkbnr
```

I can read a position directly in the debugger, and the starting position is a
plain string. For a first engine, understanding what's going on mattered more
to me than raw speed. I'd like my next engine to use bitboards.

### Play the move, then look

To know whether a move leaves the king in check, my first version had a
separate `is_pinned` function that tried to detect pinned pieces. It's a
special case, and others pile up behind it: the king moving onto an attacked
square, a move that has to block a check, en passant uncovering a line...

I replaced all of it with one simple idea: **play the move on a copy, then
check whether my king is attacked.** That covers pins, the king walking into
check and answering a check, without a single special case. `is_pinned` is
gone.

### Cheap tests first

`is_legal()` runs its checks from the cheapest to the most expensive:

1. is there a piece of the right color on the start square?
2. is the end square free, or held by an opponent that isn't the king?
3. can this piece make this move?
4. does the move leave my king in check?

Most candidate moves are rejected in the first three steps, so the most
expensive test (copying the board and looking for attacks) only runs for moves
that are worth it.

### Asking the question backwards

To know whether a square is attacked, the obvious approach is to go through
every enemy piece and ask whether it can reach that square. I do the
opposite: I start from the square and look outwards. Is there an enemy knight
one jump away? What's the first piece on each diagonal: a bishop or a queen?
On each line: a rook or a queen? An enemy king next to it? A pawn on one of
the two squares it would attack from?

It's faster, and it also avoids a classic trap: a pawn attacks diagonally but
moves straight ahead, so its movement rule can't be used to find its attacks.

### Offsets rather than indices

With a 64-square board, moving "one square to the right" is `+1`... except on
the h-file, where `h1 + 1` gives `a2`. Every move is computed as a file and
rank offset, checked against the `0..7` range, then turned back into an index.
The knight jumps, king steps, diagonals and lines live in a single table
(`include/directions.h`), shared by move generation and attack detection.

### A single source of truth for legality

Move generation doesn't have its own rules: it proposes candidate squares and
asks `is_legal()` about each of them. The rules exist in one place only, used
both for the player's moves and for the AI's. If the player can't play a move,
the AI can't either.

It's not the fastest way to generate moves, but a bug in the rules shows up
everywhere, so it gets fixed everywhere at once.

### One folder per responsibility

```
board/   creating and changing a position
rules/   what's allowed
ai/      what to play
game/    the game loop
input/   what the player types
display/ what the player sees
```

The rules know nothing about the AI, the AI knows nothing about the display.
I can rewrite the display without touching anything else. That has already
happened, it now only shows the essential information. The same goes for
swapping the evaluation.

### Small details

- **No `malloc` during search.** The move list lives on the stack, with room
  for 256 moves. The known maximum in a legal chess position is 218.
- **Integers only.** Scores are in centipawns (100 = one pawn) from white's
  point of view. "Infinity" is `1000000` rather than `INT_MIN`/`INT_MAX`,
  because `-INT_MIN` overflows.
- **Return conventions written down.** `is_legal()` returns 1 for a legal
  move, while the per-piece functions return 0 when the move is allowed. The
  header (`include/rules.h`) spells out each function's convention.

## The AI

```
best_move ──> minimax ──> quiescence ──> evaluate_white
```

**Minimax rather than negamax.** Negamax is more compact: one loop instead of
two, by flipping the sign of the score at each level. I kept the classic
version, where white maximizes and black minimizes, because it matches
directly how the scores read: positive is good for white, everywhere. That's
one less mental step when debugging.

**Alpha-beta and move ordering.** Alpha-beta skips branches that can't change
the result. It skips far more when good moves are searched first, so I put
captures first, sorted by MVV-LVA: take the most valuable piece with the least
valuable attacker. The sort is a simple stable bubble sort, which is plenty
for a few dozen moves.

**Quiescence.** If the search stops at depth 6 right after "I take your
queen", it doesn't see the recapture and thinks it won a queen. That's the
horizon effect. At depth 0, the AI keeps playing captures and promotions until
the position is quiet. Not capturing is always allowed (stand pat), so the
static evaluation acts as a floor.

**Checkmate scoring.** A checkmate is worth `100000 + remaining depth`. The
AI prefers the fastest mate, and when it is losing, it holds out as long as
possible.

**Evaluation.** Material (pawn 100, knight 320, bishop 330, rook 500, queen
900) plus a bonus or penalty depending on each piece's square, from Tomasz
Michniewski's piece-square tables. The king has two tables: sheltered behind
its pawns in the middlegame, active in the center in the endgame, once the
queens are gone or almost no pieces are left next to them.

## Strength

> **Note:** these measurements were run by AI, not by me. It set up
> the matches against Stockfish, ran them and computed the Elo estimates.

The engine played against Stockfish with its strength limited through
`UCI_Elo`, with 1 second per move for Stockfish. The games started from 16
openings, each one played once with each color.

| Opponent       | My engine                                            | Result (W / D / L)     | Score |
|----------------|------------------------------------------------------|------------------------|-------|
| Stockfish 1320 | depth 6, before quiescence search                    | 21 / 1 / 1 (23 games)  | 93 %  |
| Stockfish 1700 | depth 6, with quiescence and move ordering (current) | 13 / 3 / 16 (32 games) | 45 %  |

That puts the current version at about **1650–1700 on Stockfish's scale**,
with a margin of error of about ±120 Elo over 32 games. Against 1320, the
score is too lopsided to give a precise number, but it points the same way.

This scale is calibrated against other engines, not humans, so it doesn't
translate directly into a Lichess or Chess.com rating.

## The display

The display isn't what this project is about for me, so it was generated with
AI: I
wanted something pleasant to play with, without spending my time on it.

The pieces are pixel-art sprites drawn with the half-blocks `▀`, `▄` and `█`
in 24-bit color. The board is centered in the terminal and flipped when you
play black. Under it, one status line and nothing more:

```
Move 23  |  Black to move: check!
```

## Project structure

```
include/              one header per module
src/
├── main.c            entry point, side selection
├── board/            board setup, move creation, playing a move
├── rules/            legality, check, attacked squares, generation, mate
│   └── moves/        movement rules for each piece
├── ai/               best move, minimax, quiescence, ordering, evaluation
├── game/             game loop
├── input/            reading and parsing moves
└── display/          terminal rendering
```

The search depth is set by `AI_DEPTH` in `include/game.h`.

## What's missing

What I'd like to add next:

- **Draws** by the fifty-move rule, threefold repetition and insufficient
  material.
- **Choosing the promotion piece**, instead of always getting a queen.
- **A faster search**: I'd like the AI to think faster, to see deeper in the
  same time and to answer quickly even in complicated positions.
- **[UCI](https://www.chessprogramming.org/UCI) support**, so the engine can
  play in chess GUIs and against other engines.

My next engine will be built on **bitboards**. This one taught me the rules
and the search with a board I could read at a glance. The next step is to see
how far performance can go.

## Resources

- [Chess Programming Wiki](https://www.chessprogramming.org): the reference
  for everything about chess engines
- [Simplified Evaluation Function](https://www.chessprogramming.org/Simplified_Evaluation_Function):
  Tomasz Michniewski's piece-square tables, used in `src/ai/evaluate.c`
- [Minimax](https://www.chessprogramming.org/Minimax) and
  [Alpha-Beta](https://www.chessprogramming.org/Alpha-Beta): the search
  algorithm
- [Algorithms Explained – minimax and alpha-beta pruning](https://www.youtube.com/watch?v=l-hh51ncgDI)
  by Sebastian Lague: a visual introduction to the search
- [Quiescence Search](https://www.chessprogramming.org/Quiescence_Search):
  searching captures until the position is quiet
- [MVV-LVA](https://www.chessprogramming.org/MVV-LVA): ordering captures so
  alpha-beta prunes earlier
