/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsaq <amsaq@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 16:59:11 by zalaksya          #+#    #+#             */
/*   Updated: 2025/11/04 21:28:14 by amsaq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i])
		i++;
	return (i);
}

int	check_north_texture(char *str, t_cub *cub)
{
	cub->check->total++;
	if (cub->check->no)
		return (ft_putendl_fd("Error\n ➜ double direction", 2), 0);
	cub->check->no = 1;
	if (!ft_open(str))
		return (0);
	cub->map->p_no = ft_strdup(str);
	return (1);
}

int	check_south_texture(char *str, t_cub *cub)
{
	cub->check->total++;
	if (cub->check->so)
		return (ft_putendl_fd("Error\n ➜ double direction", 2), 0);
	cub->check->so = 1;
	if (!ft_open(str))
		return (0);
	cub->map->p_so = ft_strdup(str);
	return (1);
}

int	check_west_texture(char *str, t_cub *cub)
{
	cub->check->total++;
	if (cub->check->we)
		return (ft_putendl_fd("Error\n ➜ double direction", 2), 0);
	cub->check->we = 1;
	if (!ft_open(str))
		return (0);
	cub->map->p_we = ft_strdup(str);
	return (1);
}

int	check_east_texture(char *str, t_cub *cub)
{
	cub->check->total++;
	if (cub->check->ea)
		return (ft_putendl_fd("Error\n ➜ double direction", 2), 0);
	cub->check->ea = 1;
	if (!ft_open(str))
		return (0);
	cub->map->p_ea = ft_strdup(str);
	return (1);
}
