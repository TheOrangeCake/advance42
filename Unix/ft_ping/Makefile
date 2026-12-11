.DEFAULT_GOAL := all

NAME = ft_ping
DIR = src/
SOURCE = $(DIR)main.c		\
		 $(DIR)arg.c		\
		 $(DIR)network.c	\
		 $(DIR)packet.c		\
		 $(DIR)signal.c		\
		 $(DIR)tally.c		\
		 $(DIR)printer.c	\
		 $(DIR)utils.c

OBJ_DIR = obj
OBJECTS = $(patsubst $(DIR)%.c,$(OBJ_DIR)/%.o,$(SOURCE))

GCC = gcc
FLAGS = -Wextra -Wall -Werror
RM = rm -f

all: $(NAME)

$(OBJ_DIR)/%.o: $(DIR)%.c
	@mkdir -p $(OBJ_DIR)
	@$(GCC) $(FLAGS) -c $< -o $@

$(NAME): $(OBJECTS) | $(OBJ_DIR)
	@$(GCC) $(FLAGS) $(OBJECTS) -o $(NAME) -lm
	@echo "Built $(NAME)"

clean:
	@$(RM) -r $(OBJ_DIR)
	@echo "Deleted object files"

fclean: clean
	@$(RM) $(NAME)
	@echo "Deleted $(NAME)"

re: fclean all

.PHONY: all clean fclean re
