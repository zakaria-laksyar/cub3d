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
	mlx_hook(cub->win, MLX_KEY_PRESS, MLX_KEY_PRESS_MASK, key_press, cub);
	mlx_hook(cub->win, MLX_KEY_RELEASE, MLX_KEY_RELEASE_MASK,
		key_release, cub);
	mlx_hook(cub->win, MLX_WINDOW_CLOSE, MLX_WINDOW_CLOSE_MASK,
		close_window, cub);
	capture_mouse(cub);
	mlx_hook(cub->win, MLX_MOUSE_MOVE, MLX_MOUSE_MOVE_MASK, mouse_move, cub);
	mlx_loop_hook(cub->mlx, render, cub);
	mlx_loop(cub->mlx);
	return (close_window(cub));
}
