/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsaq <amsaq@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/02 16:03:42 by zalaksya          #+#    #+#             */
/*   Updated: 2025/11/04 22:42:32 by amsaq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

static void	center_mouse(t_cub *cub)
{
#ifdef __APPLE__
	mlx_mouse_move(cub->win, cub->map->windows_width / 2,
		cub->map->windows_height / 2);
#else
	mlx_mouse_move(cub->mlx, cub->win, cub->map->windows_width / 2,
		cub->map->windows_height / 2);
#endif
}

void	capture_mouse(t_cub *cub)
{
	center_mouse(cub);
#ifdef __APPLE__
	mlx_mouse_hide();
#else
	mlx_mouse_hide(cub->mlx, cub->win);
#endif
}

int	mouse_move(int x, int y, t_cub *cub)
{
	int	center_x;

	center_x = cub->map->windows_width / 2;
	if (x == center_x && y == (int)(cub->map->windows_height / 2))
		return (0);
	cub->player->rotation_angle += (x - center_x) * 0.0008;
	center_mouse(cub);
	return (0);
}

int	key_press(int keycode, t_cub *game)
{
	if (keycode == ESC_KEY)
		return (close_window(game));
	if (keycode == W_KEY)
		game->player->walk_directions = 1;
	if (keycode == S_KEY)
		game->player->walk_directions = -1;
	if (keycode == A_KEY)
		game->player->side_directions = -1;
	if (keycode == D_KEY)
		game->player->side_directions = 1;
	if (keycode == LEFT)
		game->player->turn_directions = -1;
	if (keycode == RIGHT)
		game->player->turn_directions = 1;
	return (0);
}

int	key_release(int keycode, t_cub *game)
{
	if (keycode == W_KEY || keycode == S_KEY)
		game->player->walk_directions = 0;
	if (keycode == A_KEY || keycode == D_KEY)
		game->player->side_directions = 0;
	if (keycode == LEFT || keycode == RIGHT)
		game->player->turn_directions = 0;
	return (0);
}

int	close_window(t_cub *game)
{
#ifdef __APPLE__
	mlx_mouse_show();
#else
	mlx_mouse_show(game->mlx, game->win);
#endif
	free_cub(game);
	free_t_cub(game);
	exit(0);
	return (0);
}
