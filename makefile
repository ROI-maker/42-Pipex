# **************************************************************************** #
#                               PIPEX ROOT MAKEFILE                             #
# **************************************************************************** #

# Compiler
CC = gcc
CFLAGS = -Wall -Wextra -Werror -Iincludes/minilib -Iincludes/minilib/ft_printf
LDFLAGS = -Lincludes/minilib -lft -lm

# Colors
GREEN  = \033[0;32m
YELLOW = \033[1;33m
BLUE   = \033[1;34m
RED    = \033[0;31m
RESET  = \033[0m

# Directories
MANDATORY_DIR = pipex_mandatory
BONUS_DIR     = pipex_bonus

# Sources
MANDATORY_SRC = $(MANDATORY_DIR)/src/pipex.c \
                $(MANDATORY_DIR)/src/utils.c

BONUS_SRC     = $(BONUS_DIR)/src/pipex_bonus.c \
                $(BONUS_DIR)/src/utils_bonus.c \
                $(BONUS_DIR)/src/spawn_childs_bonus.c

# Objects
MANDATORY_OBJ = $(MANDATORY_SRC:.c=.o)
BONUS_OBJ     = $(BONUS_SRC:.c=.o)

# Names (binaries)
MANDATORY_NAME = pipex
BONUS_NAME     = pipex_bonus

# **************************************************************************** #
#                                  RULES                                        #
# **************************************************************************** #

# -------------------- Mandatory -------------------- #
all: $(MANDATORY_NAME)

$(MANDATORY_NAME): $(MANDATORY_OBJ)
	@echo "$(YELLOW)[Linking mandatory]$(RESET)"
	@$(CC) $(MANDATORY_OBJ) $(LDFLAGS) -o $@

clean:
	@echo "$(RED)[Cleaning mandatory objects]$(RESET)"
	@rm -f $(MANDATORY_OBJ)

fclean: clean
	@echo "$(RED)[Removing mandatory binary]$(RESET)"
	@rm -f $(MANDATORY_NAME)

re: fclean all

# -------------------- Bonus -------------------- #
bonus: $(BONUS_NAME)

$(BONUS_NAME): $(BONUS_OBJ)
	@echo "$(YELLOW)[Linking bonus]$(RESET)"
	@$(CC) $(BONUS_OBJ) $(LDFLAGS) -o $@

bonus_clean:
	@echo "$(RED)[Cleaning bonus objects]$(RESET)"
	@rm -f $(BONUS_OBJ)

bonus_fclean: bonus_clean
	@echo "$(RED)[Removing bonus binary]$(RESET)"
	@rm -f $(BONUS_NAME)

bonus_re: bonus_fclean bonus

# -------------------- Compilation -------------------- #
%.o: %.c
	@echo "$(GREEN)[Compiling]$(RESET) $<"
	@$(CC) $(CFLAGS) -c $< -o $@

.PHONY: all re clean fclean bonus bonus_clean bonus_fclean bonus_re
