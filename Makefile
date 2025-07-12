NAME = philo

SRC = main.c
OBJ = $(SRC:.c=.o)

FLAGS = -Wall -Wextra -Werror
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