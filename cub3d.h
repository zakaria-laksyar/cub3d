/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 16:32:43 by zalaksya          #+#    #+#             */
/*   Updated: 2025/07/14 17:06:21 by zalaksya         ###   ########.fr       */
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
	int	total;
	int	no;
	int	so;
	int	we;
	int	ea;
	int	f;
	int	c;
}	t_check;

typedef struct s_cub
{
	t_data	*data;
	t_check *check;
}	t_cub;

# define BUFFER_SIZE 100

char	*ft_substr(char const *s, unsigned int start, size_t len);
int		check_direction_and_color(char **str, t_cub *cub, int *i);
int		ft_strcmp(const char *s1, const char *s2);
char	*ft_strndup(char const *str, size_t len);
char	*ft_strjoin(char *s1, const char *s2);
int     count_word(char const *str, char c);
char	*ft_strrchr(const char *str, int c);
char	**ft_split(char const *s, char c);
char	*ft_strchr(const char *s, int c);
int		parsing(char *file, t_cub *cub);
char	**ft_free(char **ft_split_res);
void	ft_putendl_fd(char *s, int fd);
int		ft_check(char *str, char c);
char	*ft_strdup(const char *s1);
int		check_elements(char *str);
int check_north_texture(char *str, t_cub *cub);
int merge_floor_color(char *str, t_cub *cub);
size_t	ft_strlen(const char *s);
int merge_ceiling_color(char *str, t_cub *cub);
long	ft_atoi(const char *str);
char	*get_next_line(int fd);
int check_south_texture(char *str, t_cub *cub);
int		count_coma(char *str);
int check_west_texture(char *str, t_cub *cub);
int		ft_open(char *str);
int check_east_texture(char *str, t_cub *cub);

#endif