/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 09:24:01 by zalaksya          #+#    #+#             */
/*   Updated: 2025/08/22 15:00:13 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int rgb(int r, int g, int b, int a)
{
	return(r << 24 | g << 16 | b << 8 | a);
}
int check_player(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}
void draw_scware(int i, int j, char c, mlx_image_t* img)
{
	int x;
	int y;
	int x_stop;
	int y_stop;

	x = i;
	x_stop = x + 32;
	while (x < x_stop)
	{
		y = j;
		y_stop = y + 32;
		while (y < y_stop)
		{
			if (c == '1')
				mlx_put_pixel(img, y, x, rgb(234, 239, 44, 255));
			else
				mlx_put_pixel(img, y, x, rgb(42, 97, 161, 255));
			y++;
		}
		x++;
	}
}

// ft_hook()

void	draw_player(char **map,  mlx_image_t* img)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (map[i])
	{
		while (map[i][j])
		{
			if (check_player(map[i][j]))
			{
				draw_scware(i * 32, j * 32 , map[i][j], img);
				return ;
				// mlx_put_pixel(img, i, j, rgb(255, 30, 0, 255));
				
			}
			j++;
		}
		i++;
	}
}
void	draw_2d_map(t_map *map)
{
	int	i;
	int	j;

	i = 0;
	mlx_set_setting(MLX_MAXIMIZED, true);
	mlx_t* mlx = mlx_init(map->width * 32 , map->height * 32, "cub3d", NULL);
	mlx_image_t* img = mlx_new_image(mlx, map->width * 32 , map->height * 32);
	mlx_image_to_window(mlx, img, 0, 0);
	while (map->map[i])
	{
		j = 0;
		while (map->map[i][j])
		{
			draw_scware(i * 32, j * 32, map->map[i][j], img);
			j++;
		}
		i++;
	}
	// draw_player(map->map, img);
	i = 0;
	j = 0;
	// while (map->map[i])
	// {
	// 	j = 0;
	// 	while (map->map[i][j])
	// 	{
	// 		if (check_player(map->map[i][j]))
	// 		{
	// 			int x = i * 32;
	// 			int xf = x + 32 ;
	// 			while (x < xf)
	// 			{
	// 				int y = j * 32;
	// 				int yf = y + 32 ;
	// 				while (y < yf)
	// 				{
	// 					// printf("x : %d\n", x);
	// 					// printf("y : %d\n", y);
	// 					if (x == y) 
	// 					{
	// 						puts("hh");
	// 						mlx_put_pixel(img, y, x, rgb(0, 255, 0, 255));
	// 					}
	// 					else
	// 						mlx_put_pixel(img, y, x, rgb(255, 0, 0, 255));
	// 					y++;
	// 				}
	// 				x++;
	// 			}
	// 		}
	// 		j++;
	// 	}
	// 	i++;
	// }
	while (map->map[i])
	{
		j = 0;
		while (map->map[i][j])
		{
			if (check_player(map->map[i][j]))
			{
				int x = i * 32;
				int xf = x + 32 - 16 ;
				while (x  < xf)
				{
					int y = j * 32;
					int yf = y + 32 - 16;
					while (y < yf)
					{
						mlx_put_pixel(img, y, x, rgb(255, 0, 0, 255));
						y++;
					}
					x++;
				}
			}
			j++;
		}
		i++;
	}
	
	mlx_loop(mlx);
	// mlx_loop_hook(mlx, ft_hok, NULL);
	mlx_terminate(mlx);
}

int raycasting(t_cub *cub)
{
	draw_2d_map(cub->map);
	return (0);
}






