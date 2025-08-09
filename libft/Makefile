# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: olreshet <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/06/21 14:53:03 by olreshet          #+#    #+#              #
#    Updated: 2024/07/09 16:41:31 by olreshet         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

GREEN = \033[0;92m
CYAN = \033[0;96m
DEFAULT = \033[0;39m
BLUE = \033[0;94m

NAME	= libft.a

HEADER	= libft.h
INCLUDE = -I ./

CFLAGS	= -Wall -Wextra -Werror
NORM	= norminette -R CheckForbiddenSourceHeader
RM		= rm -f
AR		= ar -rcs

SRC = ft_isalpha.c ft_isdigit.c ft_isalnum.c ft_strlcpy.c ft_strncmp.c \
      ft_isprint.c ft_isascii.c ft_tolower.c ft_toupper.c ft_strchr.c \
      ft_strrchr.c ft_strlen.c ft_strlcat.c ft_memset.c ft_memcpy.c \
      ft_memmove.c ft_memcmp.c ft_atoi.c ft_strnstr.c ft_calloc.c ft_strdup.c \
      ft_bzero.c ft_memchr.c ft_substr.c ft_putchar_fd.c ft_putstr_fd.c \
      ft_putendl_fd.c ft_putnbr_fd.c ft_striteri.c ft_strjoin.c  \
      ft_split.c ft_itoa.c ft_strmapi.c ft_strtrim.c \
	  
BSRC = ft_lstnew_bonus.c ft_lstadd_front_bonus.c ft_lstsize_bonus.c \
            ft_lstlast_bonus.c ft_lstadd_back_bonus.c ft_lstdelone_bonus.c \
            ft_lstclear_bonus.c ft_lstiter_bonus.c ft_lstmap_bonus.c

S_OBJ = $(SRC:.c=.o)
BSRC_OBJ = $(BSRC:.c=.o)

all: $(NAME)

$(S_OBJ): %.o : %.c ${HEADER} Makefile
	@$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@
	@echo "$(GREEN)Compiling $<...$(DEFAULT)"

$(BSRC_OBJ): %.o : %.c ${HEADER} Makefile
	@$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@
	@echo "$(GREEN)Compiling bonus $<...$(DEFAULT)"

$(NAME) : $(S_OBJ)
	@$(AR) $(NAME) $(S_OBJ)
	@echo "$(BLUE)Library compiled successfully!$(DEFAULT)"

bonus:	$(BSRC_OBJ)
	@$(AR) $(NAME) $(BSRC_OBJ)
	@echo "$(CYAN)Bonus part of library compiled successfully!$(DEFAULT)"

clean:
	@$(RM) $(S_OBJ) $(BSRC_OBJ) 
	@echo "$(CYAN)Cleaned object files.$(DEFAULT)"	
	
fclean: clean
	@$(RM) $(NAME)
	@echo "$(CYAN)Removed binary $(NAME).$(DEFAULT)"

re: fclean all

rebonus: fclean all bonus

norm:
	$(NORM)

.PHONY: all clean fclean re norm bonus
