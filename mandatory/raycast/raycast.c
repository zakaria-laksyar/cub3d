/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycast.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsaq <amsaq@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 22:40:42 by amsaq             #+#    #+#             */
/*   Updated: 2025/11/04 22:43:43 by amsaq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	draw_ceiling_floor(t_cub *cub, int x, int y, int start)
{
	if (y < start)
		my_mlx_pixel_put(cub, x, y, cub->map->c_color);
	else
		my_mlx_pixel_put(cub, x, y, cub->map->f_color);
}

void	run_dda(t_dda *dda, t_map *map)
{
	int	hit;

	hit = 0;
	while (!hit)
	{
		if (dda->x_dist < dda->y_dist)
		{
			dda->x_dist += dda->x_line_length;
			dda->x += dda->x_step;
			dda->wall_face = 0;
		}
		else
		{
			dda->y_dist += dda->y_line_length;
			dda->y += dda->y_step;
			dda->wall_face = 1;
		}
		hit = is_wall(dda->x, dda->y, map);
	}
}

void	final_calculation(t_cub *cub, t_ray *ray, t_dda *dda)
{
	if (dda->wall_face == 0)
	{
		ray->distance = dda->x_dist - dda->x_line_length;
		ray->is_facing_we = (dda->x_step == -1);
		ray->is_facing_ea = (dda->x_step == 1);
	}
	else
	{
		ray->distance = dda->y_dist - dda->y_line_length;
		ray->is_facing_no = (dda->y_step == -1);
		ray->is_facing_so = (dda->y_step == 1);
	}
	ray->distance *= cub->map->tile_size;
	ray->distance *= cos(cub->player->rotation_angle - ray->ray_angle);
	if (ray->distance < 0.000001)
		ray->distance = 0.000001;
}

void	cast_ray(t_cub *cub, t_ray *ray, t_dda	*dda)
{
	set_dda_start(dda, cub, ray);
	run_dda(dda, cub->map);
	final_calculation(cub, ray, dda);
}

void	cast_all_rays(t_cub *cub)
{
	double	start_angle;
	double	angle_step;
	t_ray	ray;
	t_dda	dda;
	int		x;

	start_angle = cub->player->rotation_angle - (cub->player->fov / 2.0);
	angle_step = cub->player->fov / (double)cub->map->windows_width;
	x = 0;
	while (x < cub->map->windows_width)
	{
		ray.ray_angle = normalize_angle(start_angle + (x * angle_step));
		cast_ray(cub, &ray, &dda);
		draw_wall(cub, x, &ray, &dda);
		x++;
	}
}
