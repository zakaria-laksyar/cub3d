/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_minimap_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsaq <amsaq@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/02 16:07:10 by zalaksya          #+#    #+#             */
/*   Updated: 2025/11/04 22:42:55 by amsaq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	my_mlx_pixel_put(t_cub *game, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= game->map->windows_width || y < 0
		|| y >= game->map->windows_height)
		return ;
	dst = game->addr + (y * game->line_length + x * (game->bpp / 8));
	*(unsigned int *)dst = color;
}

void	init_minimap(t_cub *game, t_minimap *mini)
{
	mini->scale = 15;
	mini->width = 100;
	mini->height = 100;
	mini->offset_x = 10;
	mini->offset_y = 10;
	mini->start_x = (int)(game->player->x / game->map->tile_size)
		- mini->width / (2 * mini->scale);
	mini->start_y = (int)(game->player->y / game->map->tile_size)
		- mini->height / (2 * mini->scale);
}

void	render_minimap(t_cub *game)
{
	t_minimap	mini;

	init_minimap(game, &mini);
	draw_minimap_tiles(game, mini);
	draw_minimap_border(game, mini);
	draw_player(game, mini);
}
