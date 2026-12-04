/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 10:41:30 by zalaksya          #+#    #+#             */
/*   Updated: 2025/11/05 11:52:02 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_BONUS_H
# define CUB3D_BONUS_H

# include <unistd.h>
# include <stdlib.h>
# include <math.h>
# include <fcntl.h>
# include <limits.h>
# include "../mlx/mlx.h"

# define W_KEY 119
# define S_KEY 115
# define A_KEY 97
# define D_KEY 100
# define ESC_KEY 65307
# define UP_ARROW 65362
# define DOWN_ARROW 65364
# define LEFT 65361
# define RIGHT 65363
# define SPACE 32
# define BUFFER_SIZE 100

typedef struct s_dda
{
	int		hit_x;
	int		hit_y;
	int		x;
	int		y;
	double	x_line_length;
	double	y_line_length;
	double	x_dist;
	double	y_dist;
	int		x_step;
	int		y_step;
	int		wall_face;
	double	distance;
}	t_dda;

typedef struct s_minimap
{
	int	scale;
	int	width;
	int	height;
	int	offset_x;
	int	offset_y;
	int	start_x;
	int	start_y;
}	t_minimap;

typedef struct s_ray
{
	double	ray_angle;
	double	distance;
	int		color;
	int		is_facing_no;
	int		is_facing_so;
	int		is_facing_we;
	int		is_facing_ea;
	double	taile_x;
	double	taile_y;
	double	fraction;
	double	tex_x;
	double	tex_y;
}	t_ray;

typedef struct s_check
{
	int	total;
	int	no;
	int	so;
	int	we;
	int	ea;
	int	f;
	int	c;
}	t_check;

typedef struct s_player
{
	double	x;
	double	y;
	double	radius;
	int		turn_directions;
	int		walk_directions;
	int		side_directions;
	double	rotation_angle;
	double	move_speed;
	double	rotation_speed;
	double	fov;
}	t_player;

typedef struct s_map
{
	unsigned int	c_color;
	unsigned int	f_color;
	char			*p_ea;
	char			*p_so;
	char			*p_we;
	char			*p_no;
	char			**map;
	int				width;
	int				height;
	int				res;
	int				number_rays;
	int				tile_size;
	double			windows_width;
	double			windows_height;
}	t_map;

typedef struct s_tex
{
	void	*img;
	char	*addr;
	int		w;
	int		h;
	int		bpp;
	int		line_len;
	int		endian;
}	t_tex;

typedef struct var
{
	int		start;
	int		end;
	int		y;
	double	n;
	t_tex	*tex;
	int		img_x;
	double	p;
	int		img_y;
}	t_var;

typedef struct s_textures
{
	t_tex	no;
	t_tex	so;
	t_tex	we;
	t_tex	ea;
}	t_textures;

typedef struct s_cub
{
	t_player	*player;
	t_check		*check;
	t_textures	*tex;
	t_map		*map;
	void		*mlx;
	void		*win;
	void		*img;
	char		*addr;
	int			bpp;
	int			line_length;
	int			endian;
}	t_cub;

void	draw_wall(t_cub *cub, int column_x, t_ray *ray, t_dda *dda);
void	draw_minimap_border(t_cub *game, t_minimap mini);
void	draw_minimap_tiles(t_cub *game, t_minimap mini);
void	draw_tile(t_cub *game, t_minimap mini, int x, int y);
void	draw_player(t_cub *game, t_minimap mini);
char	*ft_substr(char const *s, unsigned int start, size_t len);
void	draw_ceiling_floor(t_cub *cub, int x, int y, int start);
void	my_mlx_pixel_put(t_cub *game, int x, int y, int color);
int		processe_line(char *str, t_cub *cub, char **joined);
int		parce_direction(char *key, char *value, t_cub *cub);
void	set_dda_start(t_dda *dda, t_cub *cub, t_ray *ray);
int		parce_colors(char *key, char *value, t_cub *cub);
int		get_texture_pixel(t_tex *tex, int x, int y);
int		merge_ceiling_color(char *str, t_cub *cub);
int		check_south_texture(char *str, t_cub *cub);
int		check_north_texture(char *str, t_cub *cub);
int		ft_strcmp(const char *s1, const char *s2);
int		is_wall(int map_x, int map_y, t_map *map);
int		is_wall(int map_x, int map_y, t_map *map);
int		check_west_texture(char *str, t_cub *cub);
int		check_east_texture(char *str, t_cub *cub);
char	*ft_strndup(char const *str, size_t len);
int		merge_floor_color(char *str, t_cub *cub);
int		mouse_move(int x, int y, t_cub *cub);
int		key_release(int keycode, t_cub *game);
char	*ft_strjoin(char *s1, const char *s2);
int		key_press(int keycode, t_cub *game);
int		count_word(char const *str, char c);
int		parce_map(char *joined, t_cub *cub);
char	*ft_strrchr(const char *str, int c);
int		ft_len(size_t index, char *n_line);
char	*extract_value(char *str, int *i);
int		check_elements_number(t_cub *cub);
char	**ft_split(char const *s, char c);
char	*ft_strtrim(char *s1, char *set);
char	*ft_strchr(const char *s, int c);
char	*extract_key(char *str, int *i);
int		parsing(char *file, t_cub *cub);
char	**ft_free(char **ft_split_res);
void	update_player_pos(t_cub *game);
void	ft_putendl_fd(char *s, int fd);
double	normalize_angle(double angle);
int		parce_map_content(t_cub *cub);
void	find_width_height(t_cub *cub);
int		ft_check(char *str, char c);
int		check_file_name(char *file);
void	render_minimap(t_cub *game);
char	*ft_strdup(const char *s1);
void	render_player(t_cub *game);
void	cast_all_rays(t_cub *cub);
int		close_window(t_cub *game);
size_t	ft_strlen(const char *s);
long	ft_atoi(const char *str);
int		is_direction(char *str);
int		is_floor_player(char c);
int		simple_check(char *str);
void	free_t_cub(t_cub *cub);
char	*get_next_line(int fd);
int		check_content(char *s);
int		count_players(char c);
int		init_game(t_cub *cub);
int		count_coma(char *str);
int		validate_map(char c);
void	free_cub(t_cub *cub);
int		start_map(char *str);
int		is_color(char *str);
int		ft_open(char *str);
double	get_angele(char c);
int		render(t_cub *cub);
int		init(t_cub *cub);
int		is_char(char c);

#endif