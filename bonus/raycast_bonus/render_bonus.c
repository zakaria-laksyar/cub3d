/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsaq <amsaq@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/02 16:06:31 by zalaksya          #+#    #+#             */
/*   Updated: 2025/11/04 22:42:51 by amsaq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

double	get_wall_hit(t_cub *cub, t_ray *ray, t_dda *dda)
{
	double	n;

	n = 0;
	if (dda->wall_face == 0)
		n = cub->player->y + ray->distance * sin(ray->ray_angle);
	else
		n = cub->player->x + ray->distance * cos(ray->ray_angle);
	n /= cub->map->tile_size;
	n -= floor(n);
	return (n);
}

t_tex	*get_texture(t_cub *cub, t_ray *ray, t_dda *dda)
{
	if (dda->wall_face == 0)
	{
		if (cos(ray->ray_angle) > 0)
			return (&cub->tex->ea);
		else
			return (&cub->tex->we);
	}
	else
	{
		if (sin(ray->ray_angle) > 0)
			return (&cub->tex->so);
		else
			return (&cub->tex->no);
	}
}

void	calculate_start_end(t_cub *cub, t_ray *ray, int *start, int *end)
{
	int		line_h;
	double	proj_plane_dist;

	proj_plane_dist = (cub->map->windows_width / 2.0)
		/ tan(cub->player->fov / 2.0);
	line_h = (int)((cub->map->tile_size / ray->distance) * proj_plane_dist);
	*start = (cub->map->windows_height / 2) - (line_h / 2);
	*end = (cub->map->windows_height / 2) + (line_h / 2);
}

void	draw_wall(t_cub *cub, int column_x, t_ray *ray, t_dda *dda)
{
	t_var	var;

	calculate_start_end(cub, ray, &var.start, &var.end);
	var.n = get_wall_hit(cub, ray, dda);
	var.tex = get_texture(cub, ray, dda);
	var.img_x = (int)(var.n * var.tex->w);
	var.y = 0;
	while (var.y < cub->map->windows_height)
	{
		if (var.y < var.start || var.y > var.end)
			draw_ceiling_floor(cub, column_x, var.y, var.start);
		else
		{
			var.img_y = (int)(var.y - var.start)
				*((double)var.tex->h / (var.end - var.start));
			my_mlx_pixel_put(cub, column_x, var.y,
				get_texture_pixel(var.tex, var.img_x, var.img_y));
		}
		var.y++;
	}
}

int	render(t_cub *cub)
{
	update_player_pos(cub);
	cast_all_rays(cub);
	render_minimap(cub);
	mlx_put_image_to_window(cub->mlx, cub->win, cub->img, 0, 0);
	return (0);
}
