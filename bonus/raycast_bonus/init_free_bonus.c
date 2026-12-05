/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_free_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsaq <amsaq@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/02 16:03:45 by zalaksya          #+#    #+#             */
/*   Updated: 2025/11/04 22:42:28 by amsaq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int	check_tex(t_textures *tex)
{
	return (!tex->ea.img || !tex->so.img || !tex->we.img || !tex->no.img);
}

void	free_cub(t_cub *cub)
{
	if (!cub->mlx)
		return ;
	if (cub->win)
		mlx_destroy_window(cub->mlx, cub->win);
	if (cub->img)
		mlx_destroy_image(cub->mlx, cub->img);
	if (cub->tex->ea.img)
		mlx_destroy_image(cub->mlx, cub->tex->ea.img);
	if (cub->tex->no.img)
		mlx_destroy_image(cub->mlx, cub->tex->no.img);
	if (cub->tex->so.img)
		mlx_destroy_image(cub->mlx, cub->tex->so.img);
	if (cub->tex->we.img)
		mlx_destroy_image(cub->mlx, cub->tex->we.img);
#ifndef __APPLE__
	mlx_destroy_display(cub->mlx);
	free(cub->mlx);
#endif
}

int	init_textures(t_cub *cub)
{
	cub->tex->ea.img = mlx_xpm_file_to_image(cub->mlx, cub->map->p_ea,
			&cub->tex->ea.w, &cub->tex->ea.h);
	cub->tex->no.img = mlx_xpm_file_to_image(cub->mlx, cub->map->p_no,
			&cub->tex->no.w, &cub->tex->no.h);
	cub->tex->so.img = mlx_xpm_file_to_image(cub->mlx, cub->map->p_so,
			&cub->tex->so.w, &cub->tex->so.h);
	cub->tex->we.img = mlx_xpm_file_to_image(cub->mlx, cub->map->p_we,
			&cub->tex->we.w, &cub->tex->we.h);
	if (check_tex(cub->tex))
		return (0);
	cub->tex->so.addr = mlx_get_data_addr(cub->tex->so.img, &cub->tex->so.bpp,
			&cub->tex->so.line_len, &cub->tex->so.endian);
	cub->tex->we.addr = mlx_get_data_addr(cub->tex->we.img, &cub->tex->we.bpp,
			&cub->tex->we.line_len, &cub->tex->we.endian);
	cub->tex->no.addr = mlx_get_data_addr(cub->tex->no.img,
			&cub->tex->no.bpp, &cub->tex->no.line_len, &cub->tex->no.endian);
	cub->tex->ea.addr = mlx_get_data_addr(cub->tex->ea.img, &cub->tex->ea.bpp,
			&cub->tex->ea.line_len, &cub->tex->ea.endian);
	return (1);
}

int	init_mlx(t_cub *cub)
{
	cub->mlx = mlx_init();
	if (!cub->mlx)
		return (ft_putendl_fd("Error\nCould not initialize MiniLibX", 2), 0);
	if (!init_textures(cub))
		return (0);
	cub->win = mlx_new_window(cub->mlx, cub->map->windows_width,
			cub->map->windows_height, "Cub3D");
	if (!cub->win)
		return (0);
	cub->img = mlx_new_image(cub->mlx, cub->map->windows_width,
			cub->map->windows_height);
	if (!cub->img)
		return (0);
	cub->addr = mlx_get_data_addr(cub->img, &cub->bpp, &cub->line_length,
			&cub->endian);
	return (cub->addr != NULL);
}

int	init_game(t_cub *cub)
{
	cub->map->tile_size = 64;
	cub->map->windows_height = 900;
	cub->map->windows_width = 1280;
	if (!init_mlx(cub))
		return (0);
	cub->player->x = (cub->player->x * cub->map->tile_size)
		+ cub->map->tile_size / 2;
	cub->player->y = (cub->player->y * cub->map->tile_size)
		+ cub->map->tile_size / 2;
	cub->player->radius = 4;
	cub->player->turn_directions = 0;
	cub->player->walk_directions = 0;
	cub->player->side_directions = 0;
	cub->player->move_speed = 0.09;
	cub->player->rotation_speed = 4 * (M_PI / 180);
	cub->player->fov = 60 * (M_PI / 180);
	cub->map->number_rays = cub->map->windows_width;
	return (1);
}
