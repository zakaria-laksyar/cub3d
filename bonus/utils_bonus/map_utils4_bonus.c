/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils4_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsaq <amsaq@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 15:34:28 by zalaksya          #+#    #+#             */
/*   Updated: 2025/11/04 21:28:16 by amsaq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int	check_aspects(char **map, int h, int w)
{
	return (is_char(map[h][w + 1]) || is_char(map[h][w - 1]));
}

int	is_floor_player(char c)
{
	return (c == '0' || c == 'N' || c == 'E' || c == 'W' || c == 'S');
}

int	next(size_t i, size_t j, char **map)
{
	return (!i || j > ft_strlen(map[i + 1]) || is_char(map[i + 1][j]));
}

int	prev(size_t i, size_t j, char **map)
{
	return (!i || j > ft_strlen(map[i - 1]) || is_char(map[i - 1][j]));
}

int	parce_map_content(t_cub *cub)
{
	size_t	i;
	size_t	j;

	i = 0;
	while (cub->map->map[i])
	{
		j = 0;
		while (cub->map->map[i][j])
		{
			if (is_floor_player(cub->map->map[i][j]))
			{
				if (!j || check_aspects(cub->map->map, i, j))
					return (ft_putendl_fd("Error\n ➜ invalid map", 2), 0);
				else if (prev(i, j, cub->map->map))
					return (ft_putendl_fd("Error\n ➜ invaldid map", 2), 0);
				else if (next(i, j, cub->map->map))
					return (ft_putendl_fd("Error\n ➜ invalid map", 2), 0);
			}
			j++;
		}
		i++;
	}
	return (1);
}
