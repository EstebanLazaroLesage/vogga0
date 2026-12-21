NAME		= chess_engine

CC			= cc
CFLAGS		=
WFLAGS		= -Wall -Wextra -Werror

# `make <cmd> f` active les flags (make réserve `-f` pour choisir le Makefile)
ifneq ($(filter f,$(MAKECMDGOALS)),)
CFLAGS		+= $(WFLAGS)
endif

BIN_DIR		= bin
SRC_DIR		= src
INC_DIR		= include

INCLUDES	= -I$(INC_DIR)

# src/main.c          point d'entree
# src/board/          creer et modifier un plateau
# src/rules/          regles : legalite d'un coup, echec, attaques, mat
# src/rules/moves/    deplacement propre a chaque piece
# src/game/           boucle de jeu
# src/input/          lecture des coups
# src/display/        affichage du plateau
SRCS		= main.c \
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
OBJS		= $(addprefix $(BIN_DIR)/, $(SRCS:.c=.o))
HEADERS		= $(wildcard $(INC_DIR)/*.h)
FLAGS_FILE	= $(BIN_DIR)/.cflags

all: $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(BIN_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS) $(FLAGS_FILE) | $(BIN_DIR)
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
