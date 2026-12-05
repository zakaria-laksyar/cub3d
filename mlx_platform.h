#ifndef MLX_PLATFORM_H
# define MLX_PLATFORM_H

# include <mlx.h>

# define MLX_KEY_PRESS 2
# define MLX_KEY_RELEASE 3
# define MLX_MOUSE_MOVE 6
# define MLX_WINDOW_CLOSE 17

# ifdef __APPLE__
#  define W_KEY 13
#  define S_KEY 1
#  define A_KEY 0
#  define D_KEY 2
#  define ESC_KEY 53
#  define LEFT 123
#  define RIGHT 124
#  define MLX_KEY_PRESS_MASK 0
#  define MLX_KEY_RELEASE_MASK 0
#  define MLX_MOUSE_MOVE_MASK 0
#  define MLX_WINDOW_CLOSE_MASK 0
# else
#  define W_KEY 119
#  define S_KEY 115
#  define A_KEY 97
#  define D_KEY 100
#  define ESC_KEY 65307
#  define LEFT 65361
#  define RIGHT 65363
#  define MLX_KEY_PRESS_MASK (1L << 0)
#  define MLX_KEY_RELEASE_MASK (1L << 1)
#  define MLX_MOUSE_MOVE_MASK (1L << 6)
#  define MLX_WINDOW_CLOSE_MASK (1L << 17)
# endif

static inline void	cub_mlx_present(void *mlx, void *win, void *img)
{
	mlx_put_image_to_window(mlx, win, img, 0, 0);
# ifdef __APPLE__
	/* Metal must finish reading the image before the next frame writes it. */
	mlx_do_sync(mlx);
# endif
}

#endif
