# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: nade-lim <nade-lim@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/02/17 16:47:27 by nade-lim          #+#    #+#              #
#    Updated: 2025/03/11 15:43:18 by nade-lim         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = so_long

SRCS = flood_fill.c handlers.c main.c map.c movement.c render.c \
		setup.c utils.c utils2.c validators.c validators2.c

OBJS = $(SRCS:.c=.o)

CC = cc
CFLAGS = -Wall -Wextra -Werror

MLX_DIR     = mlx
MLX_LIB     = $(MLX_DIR)/libmlx.a
MLX_FLAGS   = -L$(MLX_DIR) -Imlx -Ilibft -Lmlx -lmlx -lXext -lX11 -lm
INCLUDES    = -I$(MLX_DIR) -I/usr/include -I. -Ilibft

LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a

all: $(NAME)

so_long: $(OBJS) $(MLX_LIB) $(LIBFT)
		$(CC) $(CFLAGS) $(OBJS) $(MLX_FLAGS) -o $(NAME) -L$(LIBFT_DIR) -lft

%.o: %.c
		$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT):
		make -C $(LIBFT_DIR)

$(MLX_LIB):
		make -sC $(MLX_DIR) > /dev/null 2>/dev/null

clean:
		rm -f $(OBJS)
		make -C $(LIBFT_DIR) clean
		make -C $(MLX_DIR) clean

fclean: clean
		rm -f $(NAME)
		make -C $(LIBFT_DIR) fclean || true
		make -C $(MLX_DIR) clean || true
		rm -f $(MLX_LIB)
		rm -f $(MLX_DIR)/libmlx_*.a

re: fclean all

.PHONY: all clean fclean re

