/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils5.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 10:43:54 by zalaksya          #+#    #+#             */
/*   Updated: 2025/07/21 10:47:02 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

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
	return (!ft_strcmp(str, "F") || !ft_strcmp(str, "C"));
}
