/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 16:32:43 by zalaksya          #+#    #+#             */
/*   Updated: 2025/07/20 14:08:33 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "stdio.h"
# include "unistd.h"
# include "stdlib.h"
# include "fcntl.h"
# include "limits.h"

typedef struct s_data
{
	unsigned int	c_var;
	unsigned int	f_var;
}	t_data;

typedef struct s_check
{
	int		total;
	int		no;
	char	*p_ea;
	char	*p_so;
	char	*p_we;
	char	*p_no;
	int		so;
	int		we;
	int		ea;
	int		f;
	int		c;
}	t_check;

typedef struct s_map
{
	char **map;
	
}	t_map;
typedef struct s_cub
{
	t_data	*data;
	t_check *check;
	t_map	*map;
}	t_cub;

# define BUFFER_SIZE 100

char	*ft_substr(char const *s, unsigned int start, size_t len);
int		check_direction_and_color(char *str, t_cub *cub, int *i);
int		parce_direction(char *key, char *value, t_cub *cub);
int		parce_colors(char *key, char *value, t_cub *cub);
char	*ft_strtrim(char *s1, char *set);
int		merge_ceiling_color(char *str, t_cub *cub);
int		check_south_texture(char *str, t_cub *cub);
int		check_north_texture(char *str, t_cub *cub);
int		ft_strcmp(const char *s1, const char *s2);
int		check_west_texture(char *str, t_cub *cub);
int		check_east_texture(char *str, t_cub *cub);
char	*ft_strndup(char const *str, size_t len);
int		merge_floor_color(char *str, t_cub *cub);
char	*ft_strjoin(char *s1, const char *s2);
int     count_word(char const *str, char c);
char	*ft_strrchr(const char *str, int c);
char	*extract_value(char *str, int *i);
char	**ft_split(char const *s, char c);
int	processe_line(char *str, t_cub *cub, char **joined);
char	*ft_strchr(const char *s, int c);
char	*extract_key(char *str, int *i);
int		parsing(char *file, t_cub *cub);
char	**ft_free(char **ft_split_res);
int	check_file_name(char *file);
void	ft_putendl_fd(char *s, int fd);
int		ft_check(char *str, char c);
char	*ft_strdup(const char *s1);
size_t	ft_strlen(const char *s);
long	ft_atoi(const char *str);
int check_elements_number(t_cub *cub);
int		is_direction(char *str);
char	*get_next_line(int fd);
int parce_map(char *joined, t_cub *cub);
int		count_coma(char *str);
int		validate_map(char c);
int start_map(char *str);
int		ft_open(char *str);
int simple_check(char *str);
int		is_color(char *str);

#endif