/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils1_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsaq <amsaq@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 17:04:07 by zalaksya          #+#    #+#             */
/*   Updated: 2025/11/04 21:28:14 by amsaq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int	ft_isnum(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '-' || str[i] == '+')
		i++;
	if (str[i] == '\0')
		return (0);
	while (str[i])
	{
		if (!(str[i] >= '0' && str[i] <= '9'))
			return (0);
		i++;
	}
	return (1);
}

int	check_arg(char **str)
{
	return (ft_isnum(str[0]) && ft_isnum(str[1]) && ft_isnum(str[2]));
}

int	check_rang(char **s)
{
	return (0 <= ft_atoi(s[0]) && ft_atoi(s[0]) <= 255
		&& 0 <= ft_atoi(s[1]) && ft_atoi(s[1]) <= 255
		&& 0 <= ft_atoi(s[2]) && ft_atoi(s[2]) <= 255);
}

int	merge_floor_color(char *str, t_cub *cub)
{
	char	**s;

	s = NULL;
	cub->check->total++;
	if (cub->check->f)
		return (ft_putendl_fd("Error\n ➜ double floor color ", 2), 0);
	cub->check->f = 1;
	if (!count_coma(str) || count_word(str, ',') != 3)
		return (ft_putendl_fd("Error\n ➜ invalid rgb", 2), 0);
	s = ft_split(str, ',');
	if (!check_arg(s) || !check_rang(s))
		return (ft_free(s), ft_putendl_fd("Error\n ➜ invalid rgb", 2), 0);
	cub->map->f_color = (ft_atoi(s[0]) << 16)
		| (ft_atoi(s[1]) << 8) | ft_atoi(s[2]);
	ft_free(s);
	return (1);
}

int	merge_ceiling_color(char *str, t_cub *cub)
{
	char	**s;

	s = NULL;
	cub->check->total++;
	if (cub->check->c)
		return (ft_putendl_fd("Error\n ➜ double ceiling coulor", 2), 0);
	cub->check->c = 1;
	if (!count_coma(str) || count_word(str, ',') != 3)
		return (ft_putendl_fd("Error\n ➜ invalid rgb", 2), 0);
	s = ft_split(str, ',');
	if (s[3] != NULL)
		return (ft_putendl_fd("Error\n ➜ invalid rgb", 2), ft_free(s), 0);
	if (!check_arg(s) || !check_rang(s))
		return (ft_free(s), ft_putendl_fd("Error\n ➜ invalid rgb", 2), 0);
	cub->map->c_color = (ft_atoi(s[0]) << 16)
		| (ft_atoi(s[1]) << 8) | ft_atoi(s[2]);
	ft_free(s);
	return (1);
}
