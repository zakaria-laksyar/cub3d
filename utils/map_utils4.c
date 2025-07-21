/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils4.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 15:34:28 by zalaksya          #+#    #+#             */
/*   Updated: 2025/07/21 10:47:19 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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

int	is_floor_player(char c)
{
	return (c == '0' || c == 'N' || c == 'E' || c == 'W' || c == 'S');
}

int	parce_map_content(char **mp)
{
	int	i;
	int	j;

	i = 0;
	while (mp[i])
	{
		j = 0;
		while (mp[i][j])
		{
			if (is_floor_player(mp[i][j]))
			{
				if (!j || check_aspects(mp, i, j))
					return (ft_putendl_fd("Error\n ➜ invalid map", 2), 0);
				else if (!i || !ft_len(i, mp[i - 1]) || prev_line(mp, i, j))
					return (ft_putendl_fd("Error\n ➜ invalid map", 2), 0);
				else if (!mp[i + 1] || !ft_len(i, mp[i + 1])
					|| next_line(mp, i, j))
					return (ft_putendl_fd("Error\n ➜ invalid map", 2), 0);
			}
			j++;
		}
		i++;
	}
	return (1);
}
