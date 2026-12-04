/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils2_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsaq <amsaq@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 14:00:31 by zalaksya          #+#    #+#             */
/*   Updated: 2025/11/04 21:28:15 by amsaq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int	check_file_name(char *file)
{
	char	*find;

	find = ft_strrchr(file, '.');
	if (!find)
		return (0);
	if (!ft_strcmp(find, ".cub"))
		return (1);
	return (0);
}

int	start_map(char *str)
{
	int	i;

	i = 0;
	while (str[i] && str[i] != '\n')
	{
		if (!validate_map(str[i]))
		{
			return (0);
		}
		i++;
	}
	return (1);
}

int	simple_check(char *str)
{
	if (!is_direction(str) && !is_color(str))
		return (0);
	return (1);
}

int	check_content(char *s)
{
	int	i;
	int	floor;
	int	wall;
	int	player;

	floor = 0;
	player = 0;
	wall = 0;
	i = 0;
	if (!s)
		return (0);
	while (s[i])
	{
		if (s[i] == '1')
			wall++;
		else if (s[i] == '0')
			floor++;
		else if (s[i] == 'N' || s[i] == 'E' || s[i] == 'W' || s[i] == 'S')
			player++;
		i++;
	}
	if (!player || !floor || !wall)
		return (0);
	return (1);
}

int	is_direction(char *str)
{
	if (!str)
		return (0);
	return (!ft_strcmp(str, "NO") || !ft_strcmp(str, "SO")
		|| !ft_strcmp(str, "WE") || !ft_strcmp(str, "EA"));
}
