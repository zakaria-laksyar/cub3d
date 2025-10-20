/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 09:24:01 by zalaksya          #+#    #+#             */
/*   Updated: 2025/10/20 18:38:59 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int rgb(int r, int g, int b, int a)
{
    return (a << 24 | r << 16 | g << 8 | b);
}

void my_mlx_pixel_put(t_img *data, int x, int y, int color)
{
    char *dst;
    
    dst = data->addr + (y * data->line_length + x * (data->bits_per_pixel / 8));

    *(unsigned int*)dst = color;
}
void draw_circle(t_cub *cub, double cx, double cy, double r, int color)
{
    for (double y = -r; y <= r; y++)
    {
        for (double x = -r; x <= r; x++)
        {
            if (x * x + y * y <= r * r)
            {
                // mlx_put_pixel(img, cx + x, cy + y, color);
                my_mlx_pixel_put(cub->mlx->img, (int)cx + x , (int)cy + y , color);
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
            my_mlx_pixel_put(cub->mlx->img, i, j, color);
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
        my_mlx_pixel_put(cub->mlx->img, (int)x, (int)y, color);
        x += x_inc;
        y += y_inc;
    }
}

int draw_2d_map(t_cub *cub)
{
    int i = 0;
    int j;
    int img_width = cub->map->width * 32;
    int img_height = cub->map->height * 32;
    cub->mlx->img->img = mlx_new_image(cub->mlx->mlx, img_width, img_height);
    cub->mlx->img->addr = mlx_get_data_addr(cub->mlx->img->img,
        &cub->mlx->img->bits_per_pixel,
        &cub->mlx->img->line_length,
        &cub->mlx->img->endian);
    if (!cub->mlx->img->addr)
    {
        write(2, "ERROR\n", 6);
        exit(1);
    }

    // Scan the map and draw squares, and detect player position/direction
    while (cub->map->map[i])
    {
        j = 0;
        while (cub->map->map[i][j])
        {
            char cell = cub->map->map[i][j];

            // if (cell != '1' && cell != '0')
            //     fill_player(cub->player, cell, j, i);

            if (cell == '1')
                draw_square(j * 32, i * 32, cub, rgb(255, 0, 0, 255));       // Wall: red
            else 
                draw_square(j * 32, i * 32, cub, rgb(0, 0, 255, 255));       // Floor: blue


            j++;
        }
        i++;
    }

    // // Draw player as circle
    draw_circle(cub, cub->player->x * 32 + 16, cub->player->y * 32 + 16, 8, rgb(255, 255, 0, 255));

    // Draw player facing direction as line
    draw_line(cub,
        cub->player->x * 32 + 16,
        cub->player->y * 32 + 16,
        cub->player->x * 32 + 16 + cub->player->d_x * 20,
        cub->player->y * 32 + 16 + cub->player->d_y * 20,
        rgb(255, 255, 0, 255));

    mlx_put_image_to_window(cub->mlx->mlx, cub->mlx->win, cub->mlx->img->img, 0, 0);
    return 0;
}



int key(int key, t_cub *cub)
{
    if (key == ESC_KEY)
    {
        free_cub(cub);
        exit(1);
    }
    else if (key == W_KEY)
    {
        puts("hhh");
        cub->player->x += cub->player->d_x;
        cub->player->y += cub->player->d_y;
    }
    else if (key == S_KEY)
    {
        puts("hhh");
        cub->player->x -= cub->player->d_x;
        cub->player->y -= cub->player->d_y;
    }
    // else if (key == S_KEY)
    // else if (key == A_KEY)
    // else if (key == D_KEY)
    return (0);
}

int raycasting(t_cub *cub)
{
    cub->mlx->mlx  = mlx_init();
	cub->mlx->win = mlx_new_window(cub->mlx->mlx, cub->map->width * 32 ,cub->map->height * 32, "cub3d");
	mlx_loop_hook(cub->mlx->mlx, draw_2d_map, cub);
    mlx_hook(cub->mlx->win, 2, 1L<<0, key , cub);
    mlx_clear_window(cub->mlx->mlx, cub->mlx->win);
	mlx_loop(cub->mlx->mlx);
	return (0);
}





