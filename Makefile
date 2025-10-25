NAME = cub3d

SRC = main.c parsing.c raycasting.c \
		utils/map_utils5.c utils/map_utils4.c utils/parce_the_map.c utils/map_utils3.c \
		utils/map_utils2.c utils/map_utils.c utils/map_utils1.c \
		libft_utils/ft_strtrim.c libft_utils/get_next_line.c libft_utils/ft_split.c \
		helpers/helpers.c helpers/helpers1.c \


OBJ = $(SRC:.c=.o)
MLX = -I/home/zalaksya/.local/include -L/home/zalaksya/.local/lib -lmlx42 -lglfw -ldl -lm 
CFLAGS = -Wall -Wextra -Werror -g -fsanitize=address  


all: $(NAME)

$(NAME): $(OBJ)
	cc $(CFLAGS) $(OBJ)  -o $(NAME) $(MLX)

%.o: %.c cub3d.h
	cc $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)

re: fclean all

git: fclean
	git add .
	git commit -m "cub3d"
	git push
