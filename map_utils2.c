/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 14:00:31 by zalaksya          #+#    #+#             */
/*   Updated: 2025/07/20 14:13:03 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int is_color(char *str)
{
	return (!ft_strcmp(str, "F") || !ft_strcmp(str, "C"));
}

int	check_file_name(char *file)
{
	char	*find;

	find = ft_strrchr(file, '.');
	if (!ft_strcmp(find, ".cub"))
		return (1);
	return (0);
}






int start_map(char *str)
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

int simple_check(char *str)
{
	if (!is_direction(str) && !is_color(str))
		return (0);
	return (1);
}

int parce_map(char *joined, t_cub *cub)
{
	(void)cub;
	int	i;

	i = 0;
	while (joined[i])
	{
		if (joined[i] == '\n' && joined[i + 1] == '\n')
			return (ft_putendl_fd("Error \n ➜ invalid map", 2), 0);
		i++;
	}
	cub->map->map = ft_split(joined, '\n');
	return (1);
}
