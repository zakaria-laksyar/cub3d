NAME = cub3d

SRC = main.c parsing.c parce_the_map.c ft_strtrim.c map_utils3.c map_utils2.c map_utils.c map_utils1.c helpers.c helpers1.c get_next_line.c ft_split.c 
OBJ = $(SRC:.c=.o)

FLAGS = -Wall -Wextra -Werror -fsanitize=address -g
CC = cc 

all : $(NAME)

$(NAME) : $(OBJ)
	$(CC) $(FLAGS) -o $(NAME) $(OBJ) 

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