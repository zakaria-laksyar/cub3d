/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils3.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 14:02:52 by zalaksya          #+#    #+#             */
/*   Updated: 2025/10/25 16:09:17 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	check_before_parce(char *str, int *flag)
{
	int		i;
	char	*key;

	if (!ft_strcmp(str, "\n") && !*flag)
		return (1);
	i = 0;
	key = extract_key(str, &i);
	if (!start_map(str) && !simple_check(key))
		return (free(key), ft_putendl_fd("Error\n ➜ invalid map11", 2), 0);
	free(key);
	key = NULL;
	if (!*flag && start_map(str))
		*flag = 1;
	return (2);
}

int	parce_elements(char *key, char *value, t_cub *cub)
{
	if (is_direction(key))
	{
		if (!parce_direction(key, value, cub))
			return (free(key), free(value), 0);
	}
	if (is_color(key))
	{
		if (!parce_colors(key, value, cub))
			return (free(key), free(value), 0);
	}
	free(key);
	free(value);
	return (1);
}

int	join_map(char *str, char **joined)
{
	char	*tmp;

	tmp = NULL;
	if (start_map(str))
	{
		tmp = ft_strjoin(*joined, str);
		free(*joined);
		*joined = tmp;
		return (1);
	}
	return (ft_putendl_fd("Error\n ➜ invalid map22", 2), 0);
}

int	processe_line(char *str, t_cub *cub, char **joined)
{
	char		*key;
	char		*value;
	int			i;
	static int	flag;
	int			res;

	i = 0;
	res = check_before_parce(str, &flag);
	if (res == 1 || res == 0)
		return (res);
	if (!flag)
	{
		str = ft_strtrim(str, " 	\n");
		key = extract_key(str, &i);
		simple_check(key);
		value = extract_value(str, &i);
		free(str);
		if (!parce_elements(key, value, cub))
			return (free(str), 0);
	}
	if (flag)
		if (!join_map(str, joined))
			return (free(str), 0);
	return (1);
}

int	check_elements_number(t_cub *cub)
{
	return (cub->check->c && cub->check->f && cub->check->no
		&& cub->check->so && cub->check->ea && cub->check->we);
}
