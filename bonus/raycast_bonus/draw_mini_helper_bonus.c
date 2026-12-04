/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_mini_helper_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsaq <amsaq@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/02 15:38:47 by zalaksya          #+#    #+#             */
/*   Updated: 2025/11/04 22:42:25 by amsaq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	draw_ceiling_floor(t_cub *cub, int x, int y, int start)
{
	if (y < start)
		my_mlx_pixel_put(cub, x, y, cub->map->c_color);
	else
		my_mlx_pixel_put(cub, x, y, cub->map->f_color);
}

void	draw_tile(t_cub *game, t_minimap mini, int x, int y)
{
	int	map_x;
	int	map_y;
	int	color;
	int	row_len;

	map_x = x / mini.scale + mini.start_x;
	map_y = y / mini.scale + mini.start_y;
	color = 0x101010;
	if (map_x >= 0 && map_y >= 0
		&& map_y < game->map->height
		&& game->map->map[map_y])
	{
		row_len = ft_strlen(game->map->map[map_y]);
		if (map_x < row_len)
		{
			if (game->map->map[map_y][map_x] == '1')
				color = 0x808080;
			else
				color = 0x202020;
		}
	}
	my_mlx_pixel_put(game, mini.offset_x + x, mini.offset_y + y, color);
}

void	draw_player(t_cub *game, t_minimap mini)
{
	int	px;
	int	py;
	int	line_len;
	int	i;

	px = mini.width / 2 + mini.offset_x;
	py = mini.height / 2 + mini.offset_y;
	my_mlx_pixel_put(game, px, py, 0xFF0000);
	line_len = 6;
	i = 0;
	while (i < line_len)
	{
		my_mlx_pixel_put(game,
			px + (int)(cos(game->player->rotation_angle) * i),
			py + (int)(sin(game->player->rotation_angle) * i),
			0x00FF00);
		i++;
	}
}

void	draw_minimap_border(t_cub *game, t_minimap mini)
{
	int	i;

	i = 0;
	while (i <= mini.height)
	{
		my_mlx_pixel_put(game, mini.offset_x, mini.offset_y + i, 0xFFFFFF);
		my_mlx_pixel_put(game, mini.offset_x + mini.width,
			mini.offset_y + i, 0xFFFFFF);
		i++;
	}
	i = 0;
	while (i <= mini.width)
	{
		my_mlx_pixel_put(game, mini.offset_x + i, mini.offset_y, 0xFFFFFF);
		my_mlx_pixel_put(game, mini.offset_x + i,
			mini.offset_y + mini.height, 0xFFFFFF);
		i++;
	}
}

void	draw_minimap_tiles(t_cub *game, t_minimap mini)
{
	int	x;
	int	y;

	y = 0;
	while (y < mini.height)
	{
		x = 0;
		while (x < mini.width)
		{
			draw_tile(game, mini, x, y);
			x++;
		}
		y++;
	}
}
