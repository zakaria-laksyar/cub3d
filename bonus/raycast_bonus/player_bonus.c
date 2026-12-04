/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsaq <amsaq@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/02 15:43:36 by zalaksya          #+#    #+#             */
/*   Updated: 2025/11/04 22:42:37 by amsaq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	move_forward_backward(t_cub *game, t_player *p)
{
	double	new_x;
	double	new_y;
	double	move_step;

	move_step = p->walk_directions * (p->move_speed * game->map->tile_size);
	new_x = p->x + cos(p->rotation_angle) * move_step;
	new_y = p->y + sin(p->rotation_angle) * move_step;
	if (!is_wall((int)(new_x / game->map->tile_size),
		(int)(p->y / game->map->tile_size),
		game->map))
		p->x = new_x;
	if (!is_wall((int)(p->x / game->map->tile_size),
		(int)(new_y / game->map->tile_size),
		game->map))
		p->y = new_y;
}

void	move_side(t_cub *game, t_player *p)
{
	double	new_x;
	double	new_y;
	double	move_step;

	move_step = p->side_directions * (p->move_speed * game->map->tile_size);
	new_x = p->x + cos(p->rotation_angle + M_PI_2) * move_step;
	new_y = p->y + sin(p->rotation_angle + M_PI_2) * move_step;
	if (!is_wall((int)(new_x / game->map->tile_size),
		(int)(p->y / game->map->tile_size),
		game->map))
		p->x = new_x;
	if (!is_wall((int)(p->x / game->map->tile_size),
		(int)(new_y / game->map->tile_size),
		game->map))
		p->y = new_y;
}

void	update_player_pos(t_cub *game)
{
	t_player	*p;

	p = game->player;
	p->rotation_angle += p->turn_directions * p->rotation_speed;
	move_forward_backward(game, p);
	move_side(game, p);
}
