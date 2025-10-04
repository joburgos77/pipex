# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: joburgos <joburgos@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/10 16:43:53 by joburgos          #+#    #+#              #
#    Updated: 2025/04/09 20:58:00 by joburgos         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME =	pipex

SOURCE =	pipex.c\
        	pipex_utils.c\
			process.c\
			execution.c\

OBJS =	$(SOURCE:.c=.o)
MAIN =	pipex.c

FLAGS =	-Werror	-Wall	-Wextra

CC =	gcc

HEADER =	pipex.h 

LIBFT_DIR =	libft
LIBFT_H =	$(LIBFT_DIR)/libft.h
LIBFT_A =	$(LIBFT_DIR)/libft.a
OBJS_DIR =	obj

INCLUDES =	-I	$(LIBFT_DIR)

all:	$(NAME)

$(NAME):	$(OBJS)	$(LIBFT_A)
	$(CC)	$(FLAGS)	$(OBJS)	-L$(LIBFT_DIR)	-lft	-o	$(NAME)
	chmod 777	$(NAME)

$(LIBFT_A):
	$(MAKE)	-C	$(LIBFT_DIR)

clean:
	rm	-rf	$(OBJS)

fclean:	clean
	rm	-f	$(NAME)
	$(MAKE)	-C	$(LIBFT_DIR)	fclean

re:	fclean	all

%.o: %.c
	$(CC)	$(FLAGS)	$(INCLUDES)	-c	$<	-o	$@

.PHONY:	all	clean	fclean	re

