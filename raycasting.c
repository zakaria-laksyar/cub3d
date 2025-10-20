/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 09:24:01 by zalaksya          #+#    #+#             */
/*   Updated: 2025/10/20 10:51:56 by zalaksya         ###   ########.fr       */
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
// void draw_scware(int i, int j, char c, mlx_image_t* img)
// {
// 	int x;
// 	int y;
// 	int x_stop;
// 	int y_stop;

// 	x = i;
// 	x_stop = x + 32;
// 	while (x < x_stop - 1)
// 	{
// 		y = j;
// 		y_stop = y + 32;
// 		while (y < y_stop - 1)
// 		{
// 			if (c == '1')
// 				mlx_put_pixel(img, y, x, rgb(234, 239, 44, 255));
// 			else
// 				mlx_put_pixel(img, y, x, rgb(42, 97, 161, 255));
// 			y++;
// 		}
// 		x++;
// 	}
// }


// void draw_circle(mlx_image_t *img, double cx, double cy, double r, uint32_t color)
// {
//     puts("ewjfghew");
//     for (double y = -r; y <= r; y++)
//     {
//         for (double x = -r; x <= r; x++)
//         {
//             if (x * x + y * y <= r * r)
//             {
//                 mlx_put_pixel(img, cx + x, cy + y, color);
//             }
//         }
//     }
// }

// void draw_player_circle(char **map, mlx_image_t* img)
// {
//     int i = 0;
//     while (map[i])
//     {
//         int j = 0;
//         while (map[i][j])
//         {
//             if (check_player(map[i][j]))
//             {
//                 int cx = j * 32 + 16; // horizontal center of tile
//                 int cy = i * 32 + 16; // vertical center of tile
//                 draw_circle(img, cx, cy, 8, rgb(255, 0, 0, 255)); // radius 8 pixels, red color
//                 return;
//             }
//             j++;
//         }
//         i++;
//     }
// }

// void move_player(mlx_key_data_t key, t_cub *cub)
// {
//     if (key.action == MLX_KEY_ESCAPE)
//         exit (1);
//     if (key.key == MLX_KEY_W)
//     {
//         // printf("palyer->x : %f\n", cub->map->palyer->x);
//         // printf("cub->map->palyer->y : %f\n", cub->map->palyer->y);
//         cub->map->palyer->x = cub->map->palyer->x + cub->map->palyer->d_x; 
//         cub->map->palyer->y = cub->map->palyer->y + cub->map->palyer->d_y; 
//         draw_circle(cub->img, cub->map->palyer->y  * 32 + 16, cub->map->palyer->x * 32 + 16, 8, rgb(255, 0, 255, 255));
//     }

//     // if (key.key == MLX_KEY_A)
//     // if (key.key == MLX_KEY_D)
//     // if (key.key == MLX_KEY_s)

    
// }
// void move_player(mlx_key_data_t key, void *param)
// {
//     t_cub *cub = (t_cub *)param;

//     if (key.action != MLX_PRESS)
//         return;

//     if (key.key == MLX_KEY_ESCAPE)
//         exit(1);

//     if (key.key == MLX_KEY_W)
//     {
//         cub->map->palyer->x += cub->map->palyer->d_x;
//         cub->map->palyer->y += cub->map->palyer->d_y;

//         draw_circle(cub->img,
//                     cub->map->palyer->y * 32 + 16,
//                     cub->map->palyer->x * 32 + 16,
//                     8,
//                     rgb(255, 0, 255, 255));
//     }
// }

// void ft_hook(t_cub *cub)
// {
//     key_hook_player(cub->map->palyer);
// }
void	draw_2d_map(t_cub *cub)
{
	cub->mlx->mlx  = mlx_init();
	cub->mlx->win = mlx_new_image(cub->mlx->mlx, cub->map->width * 32 ,cub->map->height * 32);
	mlx_put_image_to_window(cub->mlx->mlx, cub->mlx->win, 0, 0, 0);
// 	while (cub->map->map[i])
// 	{
// 		j = 0;
// 		while (cub->map->map[i][j])
// 		{
// 			draw_scware(i * 32, j * 32, cub->map->map[i][j], cub->mlx->win);
// 			j++;
// 		}
// 		i++;
// 	}
// 	draw_circle(cub->mlx->win, cub->map->palyer->y  * 32 + 16, cub->map->palyer->x * 32 + 16, 8, rgb(255, 0, 255, 255));
//     mlx_key_hook(mlx,(mlx_keyfunc) move_player, cub);
//    i = 0;
//     while (cub->map->map[i])
// 	{
// 		j = 0;
// 		while (cub->map->map[i][j])
// 		{
// 			draw_scware(i * 32, j * 32, cub->map->map[i][j], cub->mlx->win);
// 			j++;
// 		}
// 		i++;
// 	}
// 	draw_circle(cub->mlx->win, cub->map->palyer->y  * 32 + 16, cub->map->palyer->x * 32 + 16, 8, rgb(255, 0, 255, 255));
//     printf("palyer->x : %f\n", cub->map->palyer->x);
//     printf("palyer->y : %f\n", cub->map->palyer->y);

	// mlx_loop_hook(mlx, ft_hook, cub);
	mlx_loop(cub->mlx->mlx);
}

int raycasting(t_cub *cub)
{
	draw_2d_map(cub);
	return (0);
}






