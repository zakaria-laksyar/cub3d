/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parce_the_map_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 15:59:30 by zalaksya          #+#    #+#             */
/*   Updated: 2025/11/05 11:52:11 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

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
	int	flag;

	flag = 0;
	i = 0;
	while (joined[i])
	{
		if (joined[i] == '\n' && joined[i + 1] == '\0')
			flag = 1;
		if (joined[i] == '\n' && joined[i + 1] == '\n')
			flag = 1;
		if (flag == 1 || !count_players(joined[i]))
			return (free(joined), ft_putendl_fd("Error\n ➜ invalid map", 2), 0);
		i++;
	}
	cub->map->map = ft_split(joined, '\n');
	free(joined);
	if (!parce_map_content(cub))
		return (0);
	return (1);
}
