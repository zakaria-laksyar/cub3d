/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils4.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 15:34:28 by zalaksya          #+#    #+#             */
/*   Updated: 2025/07/22 06:48:24 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	check_aspects(char **mp, int h, int w)
{
	return (is_char(mp[h][w + 1]) || is_char(mp[h][w - 1]));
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
int	is_floor_player(char c, t_map *map, int x, int y)
{
	if (c == '0' || c == 'N' || c == 'E' || c == 'W' || c == 'S')
	{
		if (c == 'N' || c == 'E' || c == 'W' || c == 'S')
		{
			map->palyer->x = x;
			map->palyer->y = y;
			map->palyer->d_x =  cos(get_angele(c));
			map->palyer->d_y = sin(get_angele(c));
			map->palyer->fov = M_PI / 3;

		}
		return (1);
	}
	return (0);
}

int	parce_map_content(t_map *mp)
{
	int	i;
	int	j;

	i = 0;
	while (mp->map[i])
	{
		j = 0;
		while (mp->map[i][j])
		{
			if (is_floor_player(mp->map[i][j], mp, i, j))
			{
				if (!j || check_aspects(mp->map, i, j))
					return (ft_putendl_fd("Error\n ➜ invalid map", 2), 0);
				else if (!i || !ft_len(i, mp->map[i - 1])
					|| prev_line(mp->map, i, j))
					return (ft_putendl_fd("Error\n ➜ invalid map", 2), 0);
				else if (!mp->map[i + 1] || !ft_len(i, mp->map[i + 1])
					|| next_line(mp->map, i, j))
					return (ft_putendl_fd("Error\n ➜ invalid map", 2), 0);
			}
			j++;
		}
		i++;
	}
	return (1);
}
