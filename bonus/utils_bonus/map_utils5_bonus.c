/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils5_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsaq <amsaq@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 10:43:54 by zalaksya          #+#    #+#             */
/*   Updated: 2025/11/04 21:28:16 by amsaq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

double	get_angele(char c)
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

int	count_players(char c)
{
	static int	flag;

	if (c == 'N' || c == 'S' || c == 'E' || c == 'W')
	{
		if (flag)
			return (0);
		flag = 1;
	}
	return (1);
}

int	ft_len(size_t index, char *n_line)
{
	if (index < ft_strlen(n_line))
		return (1);
	return (0);
}

int	is_char(char c)
{
	return (c == ' ' || c == '	' || c == '\0');
}

int	is_color(char *str)
{
	if (!str)
		return (0);
	return (!ft_strcmp(str, "F") || !ft_strcmp(str, "C"));
}
