NAME            = cub3D
NAME_BONUS      = cub3D_bonus
CC              = cc
CFLAGS          = -Wall -Wextra -Werror -fsanitize=address -g

MLX_DIR         = ./mlx
MLX_A           = $(MLX_DIR)/libmlx_Linux.a
LDFLAGS         = -L$(MLX_DIR) -lmlx_Linux -lXext -lX11 -lm -lz

SRC_MANDATORY = \
	mandatory/main.c \
	mandatory/parsing.c \
	mandatory/utils/map_utils.c \
	mandatory/utils/map_utils1.c \
	mandatory/utils/map_utils2.c \
	mandatory/utils/map_utils3.c \
	mandatory/utils/map_utils4.c \
	mandatory/utils/map_utils5.c \
	mandatory/utils/parce_the_map.c \
	mandatory/libft_utils/ft_atoi.c \
	mandatory/libft_utils/ft_strtrim.c \
	mandatory/libft_utils/get_next_line.c \
	mandatory/libft_utils/ft_split.c \
	mandatory/helpers/helpers.c \
	mandatory/helpers/helpers1.c \
	mandatory/raycast/input.c \
	mandatory/raycast/init_free.c \
	mandatory/raycast/render.c \
	mandatory/raycast/player.c \
	mandatory/raycast/raycast.c \
	mandatory/raycast/raycast_helper.c

SRC_BONUS = \
	bonus/main_bonus.c \
	bonus/parsing_bonus.c \
	bonus/utils_bonus/map_utils_bonus.c \
	bonus/utils_bonus/map_utils1_bonus.c \
	bonus/utils_bonus/map_utils2_bonus.c \
	bonus/utils_bonus/map_utils3_bonus.c \
	bonus/utils_bonus/map_utils4_bonus.c \
	bonus/utils_bonus/map_utils5_bonus.c \
	bonus/utils_bonus/parce_the_map_bonus.c \
	bonus/libft_utils_bonus/ft_atoi_bonus.c \
	bonus/libft_utils_bonus/ft_strtrim_bonus.c \
	bonus/libft_utils_bonus/get_next_line_bonus.c \
	bonus/libft_utils_bonus/ft_split_bonus.c \
	bonus/helpers_bonus/helpers_bonus.c \
	bonus/helpers_bonus/helpers1_bonus.c \
	bonus/raycast_bonus/input_bonus.c \
	bonus/raycast_bonus/init_free_bonus.c \
	bonus/raycast_bonus/render_minimap_bonus.c \
	bonus/raycast_bonus/render_bonus.c \
	bonus/raycast_bonus/player_bonus.c \
	bonus/raycast_bonus/raycast_bonus.c \
	bonus/raycast_bonus/raycast_helper_bonus.c \
	bonus/raycast_bonus/draw_mini_helper_bonus.c

OBJ_MANDATORY = $(SRC_MANDATORY:.c=.o)
OBJ_BONUS     = $(SRC_BONUS:.c=.o)

HDR_MANDATORY = mandatory/cub3d.h
HDR_BONUS     = bonus/cub3d_bonus.h

all: $(NAME)

$(NAME): $(OBJ_MANDATORY) $(MLX_A)
	$(CC) $(CFLAGS) $(OBJ_MANDATORY) $(MLX_A) $(LDFLAGS) -o $(NAME)

bonus: $(NAME_BONUS)

$(NAME_BONUS): $(OBJ_BONUS) $(MLX_A)
	$(CC) $(CFLAGS) $(OBJ_BONUS) $(MLX_A) $(LDFLAGS) -o $(NAME_BONUS)

$(MLX_A):
	make -C $(MLX_DIR)

%.o: %.c $(HDR_MANDATORY)
	$(CC) $(CFLAGS) -c $< -o $@

bonus/%.o: bonus/%.c $(HDR_BONUS)
	$(CC) $(CFLAGS) -c $< -o $@


clean: clean_mandatory clean_bonus
	make -C $(MLX_DIR) clean

clean_mandatory:
	rm -f $(OBJ_MANDATORY)

clean_bonus:
	rm -f $(OBJ_BONUS)

# Remove objects + executables
fclean: fclean_mandatory fclean_bonus

fclean_mandatory: clean_mandatory
	rm -f $(NAME)

fclean_bonus: clean_bonus
	rm -f $(NAME_BONUS)

re: fclean all

.PHONY: all bonus clean clean_mandatory clean_bonus fclean fclean_mandatory fclean_bonus re
