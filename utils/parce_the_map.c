/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parce_the_map.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 15:59:30 by zalaksya          #+#    #+#             */
/*   Updated: 2025/07/21 16:43:19 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	parce_colors(char *key, char *value, t_cub *cub)
{
	if (!ft_strcmp(key, "F"))
	{
		if (!merge_floor_color(value, cub))
			return (0);
	}
	else if (!ft_strcmp(key, "C"))
	{
		if (!merge_ceiling_color(value, cub))
			return (0);
	}
	return (1);
}

int	parce_direction(char *key, char *value, t_cub *cub)
{
	if (!ft_strcmp(key, "NO"))
	{
		if (!check_north_texture(value, cub))
			return (0);
	}
	else if (!ft_strcmp(key, "SO"))
	{
		if (!check_south_texture(value, cub))
			return (0);
	}
	else if (!ft_strcmp(key, "WE"))
	{
		if (!check_west_texture(value, cub))
			return (0);
	}
	else if (!ft_strcmp(key, "EA"))
	{
		if (!check_east_texture(value, cub))
			return (0);
	}
	return (1);
}

char	*extract_key(char *str, int *i)
{
	int	start;

	start = 0;
	while (str[*i] && str[*i] != '\n')
	{
		while (str[*i] && (str [*i] == ' ' || str[*i] == '\t'))
			(*i)++;
		if (str[*i])
		{
			start = *i;
			while (str[*i] && str [*i] != ' '
				&& str[*i] != '\t' && str[*i] != '\n')
				(*i)++;
			if (*i != start)
				return (ft_strndup(&str[start], *i - start));
			return (NULL);
		}
	}
	return (NULL);
}

char	*extract_value(char *str, int *i)
{
	int	start;

	start = 0;
	while (str[*i] && str[*i] != '\n')
	{
		while (str[*i] && (str[*i] == ' ' || str[*i] == '\t'))
			(*i)++;
		if (str[*i])
		{
			start = *i;
			while (str[*i] && str[*i] != '\n')
				(*i)++;
			if (*i != start)
				return (ft_strndup(&str[start], *i - start));
			return (NULL);
		}
	}
	return (NULL);
}

int	parce_map(char *joined, t_cub *cub)
{
	int	i;

	i = 0;
	if (!check_content(joined))
		return (free(joined), ft_putendl_fd("Error\n ➜ invalid map", 2), 0);
	while (joined[i])
	{
		if ((joined[i] == '\n' && joined[i + 1] == '\n')
			|| !count_players(joined[i]))
			return (ft_putendl_fd("Error\n ➜ invalid map", 2), 0);
		i++;
	}
	cub->map->map = ft_split(joined, '\n');
	free(joined);
	if (!parce_map_content(cub->map->map))
		return (ft_free(cub->map->map), 0);
	ft_free(cub->map->map);
	return (1);
}
