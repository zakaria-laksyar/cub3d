/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils4.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 15:34:28 by zalaksya          #+#    #+#             */
/*   Updated: 2025/10/20 16:17:08 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	check_aspects(char **map, int h, int w)
{
	return (is_char(map[h][w + 1]) || is_char(map[h][w - 1]));
}

int	prev_line(char **mp, int h, int w)
{
	return (is_char(mp[h - 1][w]) || check_aspects(mp, h - 1, w));
}

int	next_line(char **mp, int h, int w)
{
	return (is_char(mp[h + 1][w]) || check_aspects(mp, h + 1, w));
}

double get_angele(char c)
{
	if (c == 'S')
		return (M_PI_2);
	if (c == 'N')
		return (3 * M_PI_2);
	else if (c == 'E')
		return (0);
	else if (c == 'W')
		return (M_PI);
	return (0);
}
int	is_floor_player(char c)
{
	return  (c == '0' || c == 'N' || c == 'E' || c == 'W' || c == 'S');
}

int	parce_map_content(t_cub *cub)
{
	int	i;
	int	j;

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
				else if (!i || !ft_len(i, cub->map->map[i - 1])
					|| prev_line(cub->map->map, i, j))
					return (ft_putendl_fd("Error\n ➜ invalid map", 2), 0);
				else if (!cub->map->map[i + 1] || !ft_len(i, cub->map->map[i + 1])
					|| next_line(cub->map->map, i, j))
					return (ft_putendl_fd("Error\n ➜ invalid map", 2), 0);
			}
			j++;
		}
		i++;
	}
	return (1);
}
