# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: olreshet <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/09 20:19:39 by olreshet          #+#    #+#              #
#    Updated: 2025/08/09 20:23:40 by olreshet         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Program name
NAME = minishell

# Directories
SRC_DIR = src
INCLUDE_DIR = include
LIBFT_DIR = libft

# Source files
SRCS = $(SRC_DIR)/main.c

# Compiler and flags
CC = cc
CFLAGS = -Wall -Wextra -Werror
INCLUDES = -I$(INCLUDE_DIR) -I$(LIBFT_DIR)
LIBS = -L$(LIBFT_DIR) -lft

# Default target
all: $(NAME)

# Compile libft
$(LIBFT_DIR)/libft.a:
	@$(MAKE) -C $(LIBFT_DIR)

# Link the program
$(NAME): $(LIBFT_DIR)/libft.a $(SRCS)
	@$(CC) $(CFLAGS) $(INCLUDES) $(SRCS) $(LIBS) -o $(NAME)
	@echo "$(NAME) compiled successfully!"

# Clean libft
clean:
	@$(MAKE) -C $(LIBFT_DIR) clean

# Clean everything
fclean: clean
	@rm -f $(NAME)
	@$(MAKE) -C $(LIBFT_DIR) fclean

# Rebuild everything
re: fclean all

.PHONY: all clean fclean re
