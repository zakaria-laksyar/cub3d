/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parce_the_map.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 15:59:30 by zalaksya          #+#    #+#             */
/*   Updated: 2025/07/20 10:53:13 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int parce_colors(char *key, char *value, t_cub *cub)
{
	if (!ft_strcmp(key, "F"))
	{
		printf("value : %s\n", value);
		if (!merge_floor_color(value, cub))
			return (0);
	}
	else if (!ft_strcmp(key, "C"))
	{
		printf("value : %s\n", value);
		if (!merge_ceiling_color(value, cub))
			return (0);
	}
	return (1);
}

int parce_direction(char *key, char *value, t_cub *cub)
{
	if (!ft_strcmp(key, "NO"))
	{
		printf("value : %s\n", value);
		if (!check_north_texture(value, cub))
			return (0);
	}
	else if (!ft_strcmp(key, "SO"))
	{
		printf("value : %s\n", value);
		if (!check_south_texture(value, cub))
			return (0);
	}
	else if(!ft_strcmp(key, "WE"))
	{
		printf("value : %s\n", value);
		if (!check_west_texture(value, cub))
			return (0);
	}
	else if(!ft_strcmp(key, "EA"))
	{
		printf("value : %s\n", value);
		if (!check_east_texture(value, cub))
			return (0);
	}
	return (1);
}

int	is_space(char c)
{
	return (c == ' ' || c == '\t');
}

char	*extract_key(char *str, int *i)
{
	int	start;

	start = 0;
	while (str[*i] && str[*i] != '\n')
	{
		while (str[*i] && is_space(str[*i]))
			(*i)++;
		if (str[*i])
		{
			start = *i;
			while (str[*i] && !is_space(str[*i]) && str[*i] != '\n')
				(*i)++;
			if (*i != start)
				return (ft_strndup(&str[start], *i - start));
			return (NULL);
		}
		(*i)++;
	}
	return (NULL);
	
}

char	*extract_value(char *str, int *i)
{
	int	start;

	start = 0;
	while (str[*i] && str[*i] != '\n')
	{
		while (str[*i] && is_space(str[*i]))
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
		(*i)++;
	}
	return (NULL);
	
}

int is_direction(char *str)
{
	return (!ft_strcmp(str, "NO") || !ft_strcmp(str, "SO")
		|| !ft_strcmp(str, "WE") || !ft_strcmp(str, "EA"));
}

int is_color(char *str)
{
	return (!ft_strcmp(str, "F") || !ft_strcmp(str, "C"));
}
