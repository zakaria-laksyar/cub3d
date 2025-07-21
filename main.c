/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 14:24:19 by zalaksya          #+#    #+#             */
/*   Updated: 2025/07/21 17:06:31 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	init(t_cub *cub)
{
		return (0);
	cub->check = malloc(sizeof(t_check));
	if (!cub->check)
		return (0);
	cub->map = malloc(sizeof(t_check));
	if (!cub->map)
		return (0);
	cub->check->total = 0;
	cub->map->map = NULL;
	cub->map->p_ea = NULL;
	cub->map->p_we = NULL;
	cub->map->p_so = NULL;
	cub->map->p_no = NULL;
	cub->map->c_color = 0;
	cub->map->f_color = 0;
	cub->check->we = 0;
	cub->check->ea = 0;
	cub->check->so = 0;
	cub->check->no = 0;
	cub->check->f = 0;
	cub->check->c = 0;
	return (1);
}

int	main(int ac, char **av)
{
	t_cub	*cub;

	cub = malloc(sizeof(t_cub));
	if (!init(cub))
		return (1);
	if (ac != 2)
		return (1);
	if (!parsing(av[1], cub))
		return (1);
	return (0);
}
