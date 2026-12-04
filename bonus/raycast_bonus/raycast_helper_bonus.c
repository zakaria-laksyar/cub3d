/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast_helper_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsaq <amsaq@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/02 16:06:40 by zalaksya          #+#    #+#             */
/*   Updated: 2025/11/04 22:42:45 by amsaq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int	get_texture_pixel(t_tex *tex, int x, int y)
{
	char	*dst;

	dst = tex->addr + (y * tex->line_len + x * (tex->bpp / 8));
	return (*(unsigned int *)dst);
}

double	normalize_angle(double angle)
{
	angle = fmod(angle, 2 * M_PI);
	if (angle < 0)
		angle += 2 * M_PI;
	return (angle);
}

int	is_wall(int map_x, int map_y, t_map *map)
{
	if (map_x < 0 || map_y < 0
		|| map_x >= map->width || map_y >= map->height)
		return (1);
	else if (map->map[map_y][map_x] == '1')
		return (1);
	else
		return (0);
}

void	set_dda_start(t_dda *dda, t_cub *cub, t_ray *ray)
{
	double	p_x_unit;
	double	p_y_unit;

	p_x_unit = cub->player->x / cub->map->tile_size;
	p_y_unit = cub->player->y / cub->map->tile_size;
	dda->x = (int)p_x_unit;
	dda->y = (int)p_y_unit;
	dda->x_line_length = fabs(1.0 / cos(ray->ray_angle));
	dda->y_line_length = fabs(1.0 / sin(ray->ray_angle));
	if (cos(ray->ray_angle) < 0)
		dda->x_step = -1;
	else
		dda->x_step = 1;
	if (sin(ray->ray_angle) < 0)
		dda->y_step = -1;
	else
		dda->y_step = 1;
	if (dda->x_step == -1)
		dda->x_dist = (p_x_unit - dda->x) * dda->x_line_length;
	else
		dda->x_dist = (dda->x + 1 - p_x_unit) * dda->x_line_length;
	if (dda->y_step == -1)
		dda->y_dist = (p_y_unit - dda->y) * dda->y_line_length;
	else
		dda->y_dist = (dda->y + 1 - p_y_unit) * dda->y_line_length;
}

void	find_width_height(t_cub *cub)
{
	int	i;
	int	j;

	i = 0;
	while (cub->map->map[i])
	{
		j = 0;
		while (cub->map->map[i][j])
		{
			if (cub->map->map[i][j] != '1' && cub->map->map[i][j] != '0'
					&& cub->map->map[i][j] != ' '
					&& cub->map->map[i][j] != '	')
			{
				cub->player->x = j;
				cub->player->y = i;
				cub->player->rotation_angle = get_angele(cub->map->map[i][j]);
			}
			j++;
		}
		if (cub->map->width < j)
			cub->map->width = j;
		i++;
	}
	cub->map->height = i;
}
