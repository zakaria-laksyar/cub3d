/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parce_the_map.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 15:59:30 by zalaksya          #+#    #+#             */
/*   Updated: 2025/07/14 17:42:31 by zalaksya         ###   ########.fr       */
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

int	check_direction_and_color(char **str, t_cub *cub, int *i)
{
	char	**s;
	char	**b;

	s = NULL;
	b = NULL;
	int k;
	
	k = 0;
	while(str[*i])
	{
		b = ft_split(str[*i], ' ');
		if (!check_elements(b[0]))
			return (ft_free(b), 1);
		if (!parce_colors(b[0], b[1], cub))
			return (ft_free(b), 0);
		if (!parce_direction(b[0], b[1], cub))
			return (ft_free(b), 0);
		ft_free(b);
		(*i)++;
	}
	return (1);
}
