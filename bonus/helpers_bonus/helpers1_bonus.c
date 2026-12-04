/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers1_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsaq <amsaq@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/04 22:41:26 by amsaq             #+#    #+#             */
/*   Updated: 2025/11/04 22:41:28 by amsaq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	init_vars(t_cub *cub)
{
	cub->check->total = 0;
	cub->map->map = NULL;
	cub->map->p_ea = NULL;
	cub->map->p_we = NULL;
	cub->map->p_so = NULL;
	cub->map->p_no = NULL;
	cub->mlx = NULL;
	cub->img = NULL;
	cub->win = NULL;
	cub->map->c_color = 0;
	cub->map->f_color = 0;
	cub->map->width = 0;
	cub->map->height = 0;
	cub->check->we = 0;
	cub->check->ea = 0;
	cub->check->so = 0;
	cub->check->no = 0;
	cub->check->f = 0;
	cub->check->c = 0;
}

void	free_t_cub(t_cub *cub)
{
	free(cub->map->p_ea);
	free(cub->map->p_no);
	free(cub->map->p_so);
	free(cub->map->p_we);
	ft_free(cub->map->map);
	free(cub->map);
	free(cub->check);
	free(cub->player);
	free(cub->tex);
	free(cub);
}

int	init(t_cub *cub)
{
	cub->check = malloc(sizeof(t_check));
	if (!cub->check)
		return (0);
	cub->map = malloc(sizeof(t_map));
	if (!cub->map)
		return (0);
	cub->player = malloc(sizeof(t_player));
	if (!cub->player)
		return (0);
	cub->tex = malloc(sizeof(t_textures));
	if (!cub->tex)
		return (0);
	init_vars(cub);
	return (1);
}

int	ft_check(char *str, char c)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == c)
			return (1);
		i++;
	}
	return (0);
}
