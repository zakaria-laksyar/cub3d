/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils1.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 17:04:07 by zalaksya          #+#    #+#             */
/*   Updated: 2025/07/14 17:18:14 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int merge_floor_color(char *str, t_cub *cub)
{
	char	**s;

	s = NULL;
	cub->check->total++;
	if (cub->check->f)
		return (ft_putendl_fd("Error : double floor color ", 2), 0);
	cub->check->f = 1;
	if (count_word(str, ',') != 3)
		return (ft_putendl_fd("Error : invalid rgb", 2), 0);
	s = ft_split(str, ',');
	if (s[3] != NULL)
		return (ft_putendl_fd("Error : invalid rgb", 2), ft_free(s), 0);
	cub->data->f_var = (ft_atoi(s[0]) << 16) | (ft_atoi(s[1]) << 8) | ft_atoi(s[2]);
	ft_free(s);
	return (1);
}

int merge_ceiling_color(char *str, t_cub *cub)
{
	char	**s;

	s = NULL;
	cub->check->total++;
	if (cub->check->c)
		return (ft_putendl_fd("Error : double ceiling coulor", 2), 0);
	cub->check->c = 1;
	if (!count_coma(str) && count_word(str, ',') != 3)
		return (ft_putendl_fd("Error : invalid rgb", 2),  0);
	s = ft_split(str, ',');
	if (s[3] != NULL)
		return (ft_putendl_fd("Error : invalid rgb", 2), ft_free(s), 0);
	cub->data->c_var = (ft_atoi(s[0]) << 16) | (ft_atoi(s[1]) << 8) | ft_atoi(s[2]);
	ft_free(s);
	return (1);
}
