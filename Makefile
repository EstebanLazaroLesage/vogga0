NAME	= vogga0
CC		= cc
CFLAGS	= -Iinclude

# `make <cmd> f` enables the warning flags (make reserves `-f` for choosing the Makefile)
ifneq ($(filter f,$(MAKECMDGOALS)),)
CFLAGS	+= -Wall -Wextra -Werror
endif

# main.c          entry point
# board/          creating and changing a board
# rules/          rules: move legality, check, attacks, mate
# rules/moves/    movement rules of each piece
# game/           game loop
# input/          reading moves
# display/        board rendering
# ai/             search and evaluation
SRCS	= main.c \
		  board/init_board.c \
		  board/make_move.c \
		  board/play_move.c \
		  rules/is_legal.c \
		  rules/is_check.c \
		  rules/is_attacked.c \
		  rules/generate_moves.c \
		  rules/mate.c \
		  rules/moves/pawn_move.c \
		  rules/moves/knight_move.c \
		  rules/moves/bishop_move.c \
		  rules/moves/rook_move.c \
		  rules/moves/queen_move.c \
		  rules/moves/king_move.c \
		  rules/moves/slide_move.c \
		  game/game_loop.c \
		  input/parse_move.c \
		  input/read_line.c \
		  input/get_side.c \
		  display/print_board.c \
		  ai/evaluate.c \
		  ai/best_move.c \
		  ai/minimax.c \
		  ai/quiescence.c \
		  ai/move_order.c
OBJS	= $(addprefix bin/, $(SRCS:.c=.o))

all: $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

bin/%.o: src/%.c $(wildcard include/*.h) bin/.cflags
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@

# Recompile when the flags change (e.g. `make all` then `make all f`)
ifneq ($(shell cat bin/.cflags 2>/dev/null),$(strip $(CFLAGS)))
$(OBJS) $(NAME): FORCE
endif

bin/.cflags: FORCE
	@mkdir -p bin
	@echo '$(strip $(CFLAGS))' | cmp -s - $@ || echo '$(strip $(CFLAGS))' > $@

test: re $(NAME)
	@./$(NAME)

clean:
	@rm -rf bin

fclean: clean
	@rm -f $(NAME)

re: fclean all

f: $(if $(filter-out f,$(MAKECMDGOALS)),,all)
	@:

FORCE:

.PHONY: all clean fclean re test f FORCE
