/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amsaq <amsaq@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 14:24:19 by zalaksya          #+#    #+#             */
/*   Updated: 2025/11/04 21:28:03 by amsaq            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	main(int ac, char **av)
{
	t_cub	*cub;

	if (ac != 2)
		return (ft_putendl_fd("Error\n ➜ invalid arguments number", 2), 1);
	cub = malloc(sizeof(t_cub));
	if (!cub || !init(cub))
		return (free_t_cub(cub), 1);
	if (!parsing(av[1], cub))
		return (free_t_cub(cub), 1);
	if (!init_game(cub))
		return (free_cub(cub), free_t_cub(cub), 1);
	mlx_hook(cub->win, 2, 1L << 0, key_press, cub);
	mlx_hook(cub->win, 3, 1L << 1, key_release, cub);
	mlx_hook(cub->win, 17, 1L << 17, close_window, cub);
	mlx_mouse_hide(cub->mlx, cub->win);
	mlx_hook(cub->win, 6, 1L << 6, mouse_move, cub);
	mlx_loop_hook(cub->mlx, render, cub);
	mlx_loop(cub->mlx);
	free_t_cub(cub);
	free_cub(cub);
	return (0);
}
