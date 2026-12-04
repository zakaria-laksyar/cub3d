/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_utils3_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsaq <amsaq@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 14:02:52 by zalaksya          #+#    #+#             */
/*   Updated: 2025/11/04 21:28:15 by amsaq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int	check_before_parce(char *str, int *flag)
{
	int		var;
	int		i;
	char	*key;

	if (!ft_strcmp(str, "\n") && !*flag)
		return (1);
	i = 0;
	key = extract_key(str, &i);
	var = start_map(str);
	if (!var && !simple_check(key))
		return (free(key), ft_putendl_fd("Error\n ➜ invalid element", 2), 0);
	free(key);
	key = NULL;
	if (!*flag && var)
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
	return (ft_putendl_fd("Error\n ➜ invalid element", 2), 0);
}

int	parce_configue(char *str, t_cub *cub)
{
	int			i;
	char		*save;
	char		*key;
	char		*value;

	i = 0;
	save = ft_strtrim(str, " 	\n");
	key = extract_key(save, &i);
	value = extract_value(save, &i);
	if (!value)
		return (free(key), free(save),
			ft_putendl_fd("Error\n ➜ invalid element", 2), 0);
	free(save);
	if (!parce_elements(key, value, cub))
		return (0);
	return (1);
}

int	processe_line(char *str, t_cub *cub, char **joined)
{
	static int	flag;
	int			res;

	res = check_before_parce(str, &flag);
	if (res == 1 || res == 0)
		return (res);
	if (!flag)
	{
		if (!parce_configue(str, cub))
			return (0);
	}
	if (flag)
		if (!join_map(str, joined))
			return (0);
	return (1);
}
