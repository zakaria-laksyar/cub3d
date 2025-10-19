NAME = cub3d

SRC = main.c parsing.c raycasting.c \
		utils/map_utils5.c utils/map_utils4.c utils/parce_the_map.c utils/map_utils3.c \
		utils/map_utils2.c utils/map_utils.c utils/map_utils1.c \
		libft_utils/ft_strtrim.c libft_utils/get_next_line.c libft_utils/ft_split.c \
		helpers/helpers.c helpers/helpers1.c 
OBJ = $(SRC:.c=.o)


#  gcc your_program.c 
# -I/home/zalaksya/.local/include -L/home/zalaksya/.local/lib -lmlx42 -lglfw -ldl -lm -lGL -pthread -o your_program

MLX = -I/home/zalaksya/.local/include -L/home/zalaksya/.local/lib -lmlx42 -lglfw -ldl -lm -lGL -pthread 

#   -framework Cocoa -framework OpenGL -framework IOKit MLX42/build/libmlx42.a -Iinclude -lglfw -L"/mnt/homes/zalaksya/.brew/opt/glfw/lib/"

FLAGS = -Wall -Wextra -Werror -g -fsanitize=address
CC = cc 

all : $(NAME)

$(NAME) : $(OBJ)
	$(CC) $(FLAGS) -o $(NAME) $(OBJ)  $(MLX)

%.o : %.c  cub3d.h
	$(CC) $(FLAGS) -c $< -o $@  

clean :
	rm -rf $(OBJ)

fclean : clean
	rm -rf $(NAME)

re : fclean all

git :	fclean
		git add .
		git commit -m "philo"
		git push