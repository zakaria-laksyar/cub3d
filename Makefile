NAME = cub3d

SRC = main.c parsing.c raycasting.c \
		utils/map_utils5.c utils/map_utils4.c utils/parce_the_map.c utils/map_utils3.c \
		utils/map_utils2.c utils/map_utils.c utils/map_utils1.c \
		libft_utils/ft_strtrim.c libft_utils/get_next_line.c libft_utils/ft_split.c \
		helpers/helpers.c helpers/helpers1.c \



OBJ = $(SRC:.c=.o)

CFLAGS = -Wall -Wextra -Werror -I$(MLX)  -g# -fsanitize=address 
CC = cc 

MLX = ./minilibx-linux
LIB = -L$(MLX) -lmlx -lX11 -lXext -lm

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LIB) -o $(NAME)

%.o: %.c cub3d.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)

re: fclean all

git: fclean
	git add .
	git commit -m "cub3d"
	git push
