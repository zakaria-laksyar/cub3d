/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsaq <amsaq@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/02 16:03:42 by zalaksya          #+#    #+#             */
/*   Updated: 2025/11/04 22:43:27 by amsaq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	my_mlx_pixel_put(t_cub *game, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= game->map->windows_width || y < 0
		|| y >= game->map->windows_height)
		return ;
	dst = game->addr + (y * game->line_length + x * (game->bpp / 8));
	*(unsigned int *)dst = color;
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
	free_cub(game);
	free_t_cub(game);
	exit(0);
	return (0);
}
