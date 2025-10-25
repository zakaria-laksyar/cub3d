/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 09:24:01 by zalaksya          #+#    #+#             */
/*   Updated: 2025/10/25 10:55:47 by zalaksya         ###   ########.fr       */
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
    for (j = y; j < y_stop ; j++) 
    {
        for (i = x; i < x_stop ; i++)
        {
            mlx_put_pixel(cub->mlx->image, i, j, color);
            
        }
    }
}
void fill_player(t_player *player, char c, int x , int y)
{
    player->x = x * 32  + 16;
    player->y = y * 32  + 16;
    player->d_x = 0;
    player->d_y = 0;
    player->angle = get_angele(c);
	player->speed = 2;
    player->fov = 60 * (M_PI / 180);
}


void dap(t_cub *cub)
{
    int i = 0;
    int j = 0;

    while (cub->map->map[i])
    {
        j = 0;
        while (cub->map->map[i][j])
        {
            char c = cub->map->map[i][j];
            if (c == '1')
                draw_square(j * 32, i * 32, cub, rgb(255, 255, 255, 255));
            else
                draw_square(j * 32, i * 32, cub, rgb(0, 0, 0, 255));
            j++;
        }
        i++;
    }
}
void draw_map(t_cub *cub)
{
    int i = 0;
    int j = 0;

    while (cub->map->map[i])
    {
        j = 0;
        while (cub->map->map[i][j])
        {
            char c = cub->map->map[i][j];
            if (c != '1' && c != '0')
                fill_player(cub->player, c, j, i);
            if (c == '1')
                draw_square(j * 32, i * 32, cub, rgb(255, 255, 255, 255));
            else
                draw_square(j * 32, i * 32, cub, rgb(0, 0, 0, 255));
            j++;
        }
        i++;
    }
}

void  draw_line(t_cub *cub)
{
    int num = cub->map->width * 32 / cub->player->fov;
    double ray_angle = cub->player->angle - (cub->player->fov / 2);
    double angle_step = cub->player->fov / num;

    int r = 0;
    while (r < num)
    {
        double x = cub->player->x;
        double y = cub->player->y;

        int i = 0;
        while (i < 70)
        {
            mlx_put_pixel(cub->mlx->image, (int)x, (int)y, rgb(0, 255, 0, 255));
            x += cos(ray_angle);
            y += sin(ray_angle);
            i++;
        }

        ray_angle += angle_step;
        r++;
    }
}


void draw_player(t_cub *cub)
{
    draw_circle(cub, cub->player->x , cub->player->y , 5, rgb(0, 255, 0, 255));
    draw_line(cub);
}

void draw_2d_map(t_cub *cub)
{
    draw_map(cub);
    draw_player(cub);
}

void render_player(t_cub *cub)
{
    draw_circle(cub, cub->player->x  , cub->player->y , 5, rgb(0, 255, 0, 255));   
    draw_line(cub);
}

void key(void* param)
{
    t_cub *cub = param;

    if (mlx_is_key_down(cub->mlx->mlx, MLX_KEY_ESCAPE))
        mlx_close_window(cub->mlx->mlx);
    if (mlx_is_key_down(cub->mlx->mlx, MLX_KEY_W))
    {
        double new_x = 0;
        double new_y = 0;
        cub->player->d_x = cos(cub->player->angle);
        cub->player->d_y = sin(cub->player->angle);
        new_x = cub->player->x + cub->player->d_x * cub->player->speed;
        new_y = cub->player->y + cub->player->d_y * cub->player->speed;
        new_x = new_x / 32;
        new_y = new_y / 32;
        if (cub->map->map[(int)new_y][(int)new_x] != '1')
        {
            cub->player->x += cub->player->d_x * cub->player->speed;
            cub->player->y += cub->player->d_y * cub->player->speed;
        }
    }
    if (mlx_is_key_down(cub->mlx->mlx, MLX_KEY_S))
    {
        double new_x = 0;
        double new_y = 0;
        cub->player->d_x = cos(cub->player->angle);
        cub->player->d_y = sin(cub->player->angle);
        new_x = cub->player->x - cub->player->d_x * cub->player->speed;
        new_y = cub->player->y - cub->player->d_y * cub->player->speed;
        new_x = new_x / 32;
        new_y = new_y / 32;
        if (cub->map->map[(int)new_y][(int)new_x] != '1')
        {   
            new_x = cub->player->x - cub->player->d_x * cub->player->speed;
            new_y = cub->player->y -= cub->player->d_y * cub->player->speed;
        }
    }
    if (mlx_is_key_down(cub->mlx->mlx, MLX_KEY_A))
    {
        double new_x = 0;
        double new_y = 0;
        cub->player->d_x = cos(cub->player->angle - M_PI / 2);
        cub->player->d_y = sin(cub->player->angle - M_PI / 2);

        new_x = cub->player->x + cub->player->d_x * cub->player->speed;
        new_y = cub->player->y + cub->player->d_y * cub->player->speed;
        new_x = new_x / 32;
        new_y = new_y / 32;
        if (cub->map->map[(int)new_y][(int)new_x] != '1')
        {
            cub->player->x += cub->player->d_x * cub->player->speed;
            cub->player->y += cub->player->d_y * cub->player->speed;   
        }
    }
    if (mlx_is_key_down(cub->mlx->mlx, MLX_KEY_D))
    {
        double new_x = 0;
        double new_y = 0;
        cub->player->d_x = cos(cub->player->angle - M_PI / 2);
        cub->player->d_y = sin(cub->player->angle - M_PI / 2);

        new_x = cub->player->x - cub->player->d_x * cub->player->speed;
        new_y = cub->player->y - cub->player->d_y * cub->player->speed;
        new_x = new_x / 32;
        new_y = new_y / 32;
        if (cub->map->map[(int)new_y][(int)new_x] != '1')
        {
            cub->player->x -= cub->player->d_x * cub->player->speed;
            cub->player->y -= cub->player->d_y * cub->player->speed;   
        }
    }
    if (mlx_is_key_down(cub->mlx->mlx, MLX_KEY_RIGHT))
        cub->player->angle += (M_PI / 2) * M_PI / 180;
    if (mlx_is_key_down(cub->mlx->mlx, MLX_KEY_LEFT))
        cub->player->angle -= (M_PI / 2) * M_PI / 180;
    dap(cub);
    render_player(cub); 
}


int raycasting(t_cub *cub)
{
    cub->mlx->mlx  = mlx_init(cub->map->width * 32 , cub->map->height * 32, "🍑", true);
    cub->mlx->image = mlx_new_image(cub->mlx->mlx , cub->map->width * 32, cub->map->height * 32);
    mlx_image_to_window(cub->mlx->mlx, cub->mlx->image, 0, 0);
    // mlx_loop_hook(cub->mlx->mlx, draw_2d_map, cub);
    draw_2d_map(cub);
    
    mlx_loop_hook(cub->mlx->mlx, key, cub);
	mlx_loop(cub->mlx->mlx);
    
	return (0);
}





