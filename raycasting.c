/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 09:24:01 by zalaksya          #+#    #+#             */
/*   Updated: 2025/10/21 18:26:14 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int rgb(int r, int g, int b, int a)
{
    return (r << 24 | g << 16 | b << 8 | a);
}

void draw_circle(t_cub *cub, double cx, double cy, double r, int color)
{
    for (double y = -r; y <= r; y++)
    {
        for (double x = -r; x <= r; x++)
        {
            if (x * x + y * y <= r * r)
            {
                mlx_put_pixel(cub->mlx->image, cx + x, cy + y, color);
            }
        }
    }
}
void draw_square(int x, int y, t_cub *cub, int color)
{
    int i, j;
    int x_stop = x + 32;
    int y_stop = y + 32;
    for (j = y; j < y_stop - 1; j++) 
    {
        for (i = x; i < x_stop - 1; i++)
        {
            mlx_put_pixel(cub->mlx->image, i, j, color);
            
        }
    }
}




void draw_line(t_cub *cub, double x0, double y0, double x1, double y1, int color)
{
    double dx = x1 - x0;
    double dy = y1 - y0;
    int steps = (int)(fmax(fabs(dx), fabs(dy)));
    double x_inc = dx / steps;
    double y_inc = dy / steps;
    double x = x0;
    double y = y0;

    for (int i = 0; i <= steps; i++)
    {
        mlx_put_pixel(cub->mlx->image, x, y, color);
        x += x_inc;
        y += y_inc;
    }
}

void draw_2d_map(t_cub *cub)
{

    int i = 0;
    int j = 0;

    while (cub->map->map[i])
    {
        j = 0;
        while (cub->map->map[i][j])
        {
            char cell = cub->map->map[i][j];
            if (cell == '1')
                draw_square(j * 32, i * 32, cub, rgb(255, 255, 255, 255));
            else
                draw_square(j * 32, i * 32, cub, rgb(0, 0, 0, 255));
            j++;
        }
        i++;
    }

    // // // Draw player as circle
    draw_circle(cub, cub->player->x * 32 + 17, cub->player->y * 32 + 16, 5, rgb(255, 255, 0, 255));

    // // Draw player facing direction as line
    draw_line(cub,
        cub->player->x * 32 + 16,
        cub->player->y * 32 + 16,
        cub->player->x * 32 + 16 + cub->player->d_x * 20,
        cub->player->y * 32 + 16 + cub->player->d_y * 20,
        rgb(255, 255, 0, 255));
}


void key(void* param)
{
    t_cub *cub = param;

    if (mlx_is_key_down(cub->mlx->mlx, MLX_KEY_ESCAPE))
        mlx_close_window(cub->mlx->mlx);
    else if (mlx_is_key_down(cub->mlx->mlx, MLX_KEY_W))
    {
        puts("hhh");
        double move_speed = 0.1; // Move speed in tiles per frame

        double new_x = cub->player->x + cub->player->d_x * move_speed;
        double new_y = cub->player->y + cub->player->d_y * move_speed;

        int map_x = (int)new_x;
        int map_y = (int)new_y;

        // Check collision with walls ('1')
        if (cub->map->map[map_y][(int)(cub->player->x)] != '1')
            cub->player->y = new_y;

        if (cub->map->map[(int)(cub->player->y)][map_x] != '1')
            cub->player->x = new_x;

        draw_2d_map(cub);
    }
}

// void key(void* param)
// {
// 	t_cub *cub = param;

    
//     if (mlx_is_key_down(cub->mlx->mlx, MLX_KEY_ESCAPE))
//         mlx_close_window(cub->mlx->mlx);
//     else if (mlx_is_key_down(cub->mlx->mlx, MLX_KEY_W))
//     {
//         cub->player->x = cub->player->d_x * cub->player->speed;
//         cub->player->y = cub->player->d_y * cub->player->speed;
        // draw_circle(cub, cub->player->x *32 + 16 , cub->player->y * 32 + 16 , 5, rgb(255, 255, 0, 255));
//     }
//     // else if (key == MLX_KEY_D)
//     // {
        
//     // }
//     // else if (key == MLX_KEY_A)
//     // {
        
//     // }
//     // else if (key == MLX_KEY_S)
//     // {
        
//     // }
// }

int raycasting(t_cub *cub)
{
    cub->mlx->mlx  = mlx_init(cub->map->width * 32 , cub->map->height * 32, "cub3d", true);
    cub->mlx->image = mlx_w_neimage(cub->mlx->mlx , cub->map->width * 32, cub->map->height * 32);
    mlx_image_to_window(cub->mlx->mlx, cub->mlx->image, 0, 0);
    // mlx_loop_hook(cub->mlx->mlx, draw_2d_map, cub);
    draw_2d_map(cub);
    
    mlx_loop_hook(cub->mlx->mlx, key, cub);
	mlx_loop(cub->mlx->mlx);
    
	return (0);
}





