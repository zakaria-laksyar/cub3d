/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 14:24:19 by zalaksya          #+#    #+#             */
/*   Updated: 2025/08/22 14:53:52 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void free_cub(t_cub *cub)
{
	free(cub->check);
	free(cub->map);
	free(cub);
}
void f(){system("leaks cub");}
int	main(int ac, char **av)
{
	t_cub	*cub;

	// atexit(f);
	if (ac != 2)
		return (ft_putendl_fd("Error\n ➜ invalid arguments number", 2), 1);
	cub = malloc(sizeof(t_cub));
	if (!init(cub))
		return (1);
	if (!parsing(av[1], cub))
		return (free_cub(cub), 1);
	// int i;
	// i = 0;
	// while (cub->map->map[i])
	// {
	// 	printf("cub->map->map[%d] : %s\n", i, cub->map->map[i]);
	// 	i++;
	// }


	
	// printf("cub->map->c_color : %u\n" , cub->map->c_color);
	// printf("cub->map->f_color : %u\n" , cub->map->f_color);
	// printf("cub->map->p_ea : %s\n" , cub->map->p_ea);
	// printf("cub->map->p_no : %s\n" , cub->map->p_no);
	// printf("cub->map->p_so : %s\n" , cub->map->p_so);
	// printf("cub->map->p_we : %s\n" , cub->map->p_we);
	// printf("cub->map->player_x : %d\n" , cub->map->player_x);
	// printf("cub->map->player_y : %d\n" , cub->map->player_y);
	// printf("cub->map->width : %d\n" , cub->map->width);
	// printf("cub->map->height : %d\n" , cub->map->height);
	if (raycasting(cub))
		return (free_cub(cub), 1);
	free_cub(cub);
	return (0);
}
