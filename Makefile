# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: fda-cruz <fda-cruz@student.42lisboa.com    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/07 08:15:30 by fda-cruz          #+#    #+#              #
#    Updated: 2025/11/11 14:20:25 by fda-cruz         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = libftprintf.a

SRC = ft_printf.c print_1.c print_2.c

OBJ_DIR = Objects
OBJ = $(addprefix $(OBJ_DIR)/, $(SRC:.c=.o))

CC = cc
CFLAGS = -Wall -Wextra -Werror

MKDIR = mkdir -p
RM = rm -rf

all : $(NAME)

$(NAME) : $(OBJ)
	ar rcs $@ $?

$(OBJ_DIR)/%.o : %.c
	@$(MKDIR) $(OBJ_DIR)
	@$(CC) $(CFLAGS) -c $< -o $@

clean :
	@$(RM) $(OBJ_DIR)
	@echo "Removed Objects and Directory"

fclean : clean
	@$(RM) $(NAME)
	@echo "Removed $(NAME)"

re : fclean all