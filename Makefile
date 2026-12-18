NAME		= chess_engine

CC			= cc
CFLAGS		=
WFLAGS		= -Wall -Wextra -Werror

# `make <cmd> f` active les flags (make réserve `-f` pour choisir le Makefile)
ifneq ($(filter f,$(MAKECMDGOALS)),)
CFLAGS		+= $(WFLAGS)
endif

BIN_DIR		= bin

INCLUDES	= -I.

SRCS		= board.c \
			  utils.c \
			  game_logic/play.c \
			  game_logic/is_legal.c \
			  game_logic/is_pinned.c \
			  game_logic/is_check.c \
			  game_logic/move/pawn_move.c \
			  game_logic/move/rook_move.c \
			  game_logic/move/bishop_move.c \
			  game_logic/move/knight_move.c \
			  game_logic/move/queen_move.c \
			  game_logic/move/king_move.c \
			  game_logic/move/slide_move.c \
			  parsing/parse.c \
			  display/print_board.c
OBJS		= $(addprefix $(BIN_DIR)/, $(SRCS:.c=.o))
HEADERS		= board.h
FLAGS_FILE	= $(BIN_DIR)/.cflags

all: $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(BIN_DIR)/%.o: %.c $(HEADERS) $(FLAGS_FILE) | $(BIN_DIR)
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Recompile quand les flags changent (ex: `make all` puis `make all f`)
ifneq ($(shell cat $(FLAGS_FILE) 2>/dev/null),$(strip $(CFLAGS)))
$(OBJS) $(NAME): FORCE
endif

$(FLAGS_FILE): FORCE | $(BIN_DIR)
	@echo '$(strip $(CFLAGS))' | cmp -s - $@ || echo '$(strip $(CFLAGS))' > $@

$(BIN_DIR):
	@mkdir -p $(BIN_DIR)

test: re $(NAME)
	@./$(NAME)

clean:
	@rm -rf $(BIN_DIR)

fclean: clean
	@rm -f $(NAME)

re: fclean all

f: $(if $(filter-out f,$(MAKECMDGOALS)),,all)
	@:

FORCE:

.PHONY: all clean fclean re test f FORCE
