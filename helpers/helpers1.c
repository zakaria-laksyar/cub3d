/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers1.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 09:44:21 by zalaksya          #+#    #+#             */
/*   Updated: 2025/10/20 16:16:24 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

int	init(t_cub *cub)
{
	cub->check = malloc(sizeof(t_check));
	if (!cub->check)
		return (0);
	cub->map = malloc(sizeof(t_map));
	if (!cub->map)
		return (0);
	cub->player = malloc(sizeof(t_player));
	if (!cub->player)
		return (0);
	cub->mlx = malloc(sizeof(t_mlx));
	if (!cub->mlx)
		return (0);
	cub->mlx->img = malloc(sizeof(t_img));
	if (!cub->mlx->img)
		return (0);
	cub->mlx->img->img = NULL;
	cub->mlx->mlx = NULL;
	cub->check->total = 0;
	cub->map->map = NULL;
	cub->map->p_ea = NULL;
	cub->map->p_we = NULL;
	cub->map->p_so = NULL;
	cub->map->p_no = NULL;
	cub->map->c_color = 0;
	cub->map->f_color = 0;
	cub->map->width = 0;
	cub->map->height = 0;
	cub->check->we = 0;
	cub->check->ea = 0;
	cub->check->so = 0;
	cub->check->no = 0;
	cub->check->f = 0;
	cub->check->c = 0;
	return (1);
}

long	ft_atoi(const char *str)
{
	long	i;
	long	res;
	long	sign;

	i = 0;
	res = 0;
	sign = 1;
	while (str[i] == 32 || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign *= (-1);
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		res = (res * 10) + (str[i] - '0');
		if (res > INT_MAX || res < INT_MIN)
			break ;
		i++;
	}
	return (res * sign);
}

void	ft_putendl_fd(char *s, int fd)
{
	int	i;

	i = 0;
	if (!s || fd < 0)
		return ;
	while (s[i])
	{
		write(fd, &s[i], 1);
		i++;
	}
	write(fd, "\n", 1);
}

int	ft_check(char *str, char c)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == c)
			return (1);
		i++;
	}
	return (0);
}

size_t	ft_strlen(const char *s)
{
	size_t	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i])
		i++;
	return (i);
}
