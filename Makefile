# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: olreshet <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/09 20:19:39 by olreshet          #+#    #+#              #
#    Updated: 2025/09/22 00:43:58 by frubio-i         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Program name
NAME = minishell

# Directories
SRC_DIR = src
INCLUDE_DIR = includes
LIBFT_DIR = libft
OBJ_DIR = obj

# Source files organized by modules
MAIN_SRCS = $(SRC_DIR)/main/main.c \
			$(SRC_DIR)/main/shell_init.c \
			$(SRC_DIR)/main/shell_loop.c \
			$(SRC_DIR)/main/shell_process.c \
			$(SRC_DIR)/main/shell_cleanup.c

PARSER_SRCS = $(SRC_DIR)/parser/lexer_tokens.c \
              $(SRC_DIR)/parser/lexer_redirect.c \
              $(SRC_DIR)/parser/lexer_word.c \
              $(SRC_DIR)/parser/lexer_quote.c \
              $(SRC_DIR)/parser/lexer_free.c \
              $(SRC_DIR)/parser/tokenizer.c \
              $(SRC_DIR)/parser/check_syntax.c \
              $(SRC_DIR)/parser/parser_command.c \
              $(SRC_DIR)/parser/parser_redirect.c \
              $(SRC_DIR)/parser/parser_args.c \
              $(SRC_DIR)/parser/parser.c

EXEC_SRCS = $(SRC_DIR)/execution/exec.c \
            $(SRC_DIR)/execution/execution_helpers.c \
            $(SRC_DIR)/execution/execution_utils.c \
            $(SRC_DIR)/execution/execution_builtins.c \
            $(SRC_DIR)/execution/pipes.c \
            $(SRC_DIR)/execution/pipes_utils.c \
            $(SRC_DIR)/execution/pipes_exec.c \
            $(SRC_DIR)/execution/pipes_process.c \
            $(SRC_DIR)/execution/redirections.c \
            $(SRC_DIR)/execution/redirections_utils.c

BUILTIN_SRCS = $(SRC_DIR)/builtins/cd.c \
               $(SRC_DIR)/builtins/echo.c \
               $(SRC_DIR)/builtins/exit.c \
               $(SRC_DIR)/builtins/env.c \
               $(SRC_DIR)/builtins/export.c \
               $(SRC_DIR)/builtins/unset.c \
               $(SRC_DIR)/builtins/pwd.c

UTILS_SRCS = $(SRC_DIR)/utils/signals.c \
             $(SRC_DIR)/utils/signal_restore.c \
             $(SRC_DIR)/utils/env_init.c \
             $(SRC_DIR)/utils/env_get_set.c \
             $(SRC_DIR)/utils/env_unset_free.c \
             $(SRC_DIR)/utils/env_array.c \
             $(SRC_DIR)/utils/error_print.c \
             $(SRC_DIR)/utils/error_utils.c

EXPANSION_SRCS = $(SRC_DIR)/expansion/expansion.c \
                 $(SRC_DIR)/expansion/expansion_fixed.c \
                 $(SRC_DIR)/expansion/expansion_fixed_utils.c \
                 $(SRC_DIR)/expansion/expansion_utils.c \
                 $(SRC_DIR)/expansion/expansion_new.c

# All source files
SRCS = $(MAIN_SRCS) $(PARSER_SRCS) $(EXEC_SRCS) $(BUILTIN_SRCS) $(UTILS_SRCS) $(EXPANSION_SRCS)

# Object files
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# Compiler and flags
CC = cc
CFLAGS = -Wall -Wextra -Werror -g
INCLUDES = -I$(INCLUDE_DIR) -I$(LIBFT_DIR)

# Readline configuration
READLINE_PREFIX = $(shell brew --prefix readline)
CFLAGS += -I$(READLINE_PREFIX)/include
LDFLAGS = -L$(READLINE_PREFIX)/lib
LIBS = -L$(LIBFT_DIR) -lft $(LDFLAGS) -lreadline

# Colors for output
GREEN = \033[0;32m
RED = \033[0;31m
RESET = \033[0m

# Default target
all: $(NAME)

# Create object directory
$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)
	@mkdir -p $(OBJ_DIR)/main
	@mkdir -p $(OBJ_DIR)/parser
	@mkdir -p $(OBJ_DIR)/execution
	@mkdir -p $(OBJ_DIR)/builtins
	@mkdir -p $(OBJ_DIR)/utils
	@mkdir -p $(OBJ_DIR)/expansion

# Compile object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	@echo "Compiling $<..."
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Compile libft
$(LIBFT_DIR)/libft.a:
	@echo "$(GREEN)Building libft...$(RESET)"
	@$(MAKE) -C $(LIBFT_DIR)

# Link the program
$(NAME): $(LIBFT_DIR)/libft.a $(OBJS) Makefile includes/minishell.h
	@echo "$(GREEN)Linking $(NAME)...$(RESET)"
	@$(CC) $(CFLAGS) $(OBJS) $(LIBS) -o $(NAME)
	@echo "$(GREEN)$(NAME) compiled successfully!$(RESET)"

# Clean object files
clean:
	@echo "$(RED)Cleaning object files...$(RESET)"
	@rm -rf $(OBJ_DIR)
	@$(MAKE) -C $(LIBFT_DIR) clean

# Clean everything
fclean: clean
	@echo "$(RED)Cleaning executable...$(RESET)"
	@rm -f $(NAME)
	@$(MAKE) -C $(LIBFT_DIR) fclean

# Rebuild everything
re: fclean all

# Show help
help:
	@echo "Available targets:"
	@echo "  all     - Build the program"
	@echo "  clean   - Remove object files"
	@echo "  fclean  - Remove object files and executable"
	@echo "  re      - Rebuild everything"
	@echo "  help    - Show this help"

.PHONY: all clean fclean re help
