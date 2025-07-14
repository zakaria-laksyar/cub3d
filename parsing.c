/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 09:45:31 by zalaksya          #+#    #+#             */
/*   Updated: 2025/07/14 12:49:08 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"


int	check_file_name(char *file)
{
	char	*find;

	find = ft_strrchr(file, '.');
	if (!ft_strcmp(find, ".cub"))
		return (1);
	return (0);
}

char *read_and_join(int fd)
{
	char	*tmp;
	char	*line;
	char	*joined;

	joined = NULL;
	line = NULL;
	tmp = NULL;
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		tmp = ft_strjoin(joined, line);
		free(joined);
		free(line);
		line = NULL;
		joined = tmp;
	}
	close(fd);
	return (joined);
}

int	check_elements(char *str)
{
	return (!ft_strcmp(str, "NO") || !ft_strcmp(str, "SO")
		|| !ft_strcmp(str, "WE") || !ft_strcmp(str, "EA")
		|| !ft_strcmp(str, "F") || !ft_strcmp(str, "C"));
}


int ft_open(char *str)
{
	int	fd;
	fd = open(str, O_RDONLY);
	if (fd < 0)
		return (ft_putendl_fd("Error : failed to open texture", 2), 0);
	close(fd);
	return (1);
}

int	count_coma(char *str)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (str[i])
	{
		if (str[i] == ',')
			j++;
		i++;
	}
	if (j != 2)
		return (0);
	return (1);	
}

int	check_direction_and_color(char *str, t_cub *cub)
{
	char	**s;
	char	**b;

	s = NULL;
	b = NULL;
	b = ft_split(str, ' ');
	if (!check_elements(b[0]))
		return (ft_free(b), 1);
	if (!ft_strcmp(b[0], "F"))
	{
		cub->check->total++;
		if (cub->check->f)
			return (ft_putendl_fd("Error : double direction", 2), 0);
		cub->check->f = 1;
		if (count_word(b[1], ',') != 3)
			return (ft_putendl_fd("Error : invalid rgb", 2), ft_free(b),  0);
		s = ft_split(b[1], ',');
		if (s[3] != NULL)
			return (ft_putendl_fd("Error : invalid rgb", 2), ft_free(b), ft_free(s), 0);
		cub->data->f_var = (ft_atoi(s[0]) << 16) | (ft_atoi(s[1]) << 8) | ft_atoi(s[2]);
		ft_free(s);
	}
	else if (!ft_strcmp(b[0], "C"))
	{
		cub->check->total++;
		if (cub->check->c)
			return (ft_putendl_fd("Error : double direction", 2), 0);
		cub->check->c = 1;
		if (!count_coma(b[1]) && count_word(b[1], ',') != 3)
			return (ft_putendl_fd("Error : invalid rgb", 2), ft_free(b),  0);
		s = ft_split(b[1], ',');
		if (s[3] != NULL)
			return (ft_putendl_fd("Error : invalid rgb", 2), ft_free(b), ft_free(s), 0);
		cub->data->c_var = (ft_atoi(s[0]) << 16) | (ft_atoi(s[1]) << 8) | ft_atoi(s[2]);
		ft_free(s);
	}

	
	// else if (!ft_strcmp(b[0], "NO"))
	// {
	// 	cub->check->total++;
	// 	if (cub->check->no)
	// 		return (ft_putendl_fd("Error : double direction", 2), 0);
	// 	cub->check->no = 1;
	// 	if (!ft_open(b[1]))
	// 		return (ft_free(b), 0);
	// }
	// else if (!ft_strcmp(b[0], "SO"))
	// {
	// 	cub->check->total++;
	// 	if (cub->check->so)
	// 		return (ft_putendl_fd("Error : double direction", 2), 0);
	// 	cub->check->so = 1;
	// 	if (!ft_open(b[1]))
	// 		return (ft_free(b), 0);
	// }
	// else if(!ft_strcmp(b[0], "WE"))
	// {
	// 	cub->check->total++;
	// 	if (cub->check->we)
	// 		return (ft_putendl_fd("Error : double direction", 2), 0);
	// 	cub->check->we = 1;
	// 	if (!ft_open(b[1]))
	// 		return (ft_free(b), 0);
	// }
	// else if(!ft_strcmp(b[0], "EA"))
	// {
	// 	cub->check->total++;
	// 	if (cub->check->ea)
	// 		return (ft_putendl_fd("Error : double direction", 2), 0);
	// 	cub->check->ea = 1;
	// 	if (!ft_open(b[1]))
	// 		return (ft_free(b), 0);
	// }
	if (cub->check->total > 6)
		return (ft_free(b), 0);
	return (ft_free(b), 1);
}

int validate_map(char c)
{
	return (c == '1' || c == '0' || c == 'W'
		|| c == 'N' || c == 'S' || c == 'E');
}

int check_lines(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if(!validate_map(str[i]))
			return (ft_putendl_fd("Error : invalid map", 2), 0);
		i++;
	}
	return (1);
}

int check_map(char **str, int *i)
{
	while (str[*i])
	{
		if (!check_lines(str[*i]))
			return (0);
		(*i)++;
	}
	return (1);
}

int parce_the_map(char *str, t_cub *cub)
{
	char	**s;
	int		i;

	i = 0;
	s = ft_split(str, '\n');
	while (s[i])
	{	
		if (!check_direction_and_color(s[i], cub))
			return (ft_free(s), 0);
		else if (validate_map(s[i][0]) && !check_map(s, &i))
			return (ft_free(s), 0);
		i++;
	}
	
	return (ft_free(s), 1);
}

int	parsing(char *file, t_cub *cub)
{
	char	*str;
	int		fd;

	if (!check_file_name(file))
		return (0);
	fd = open(file, O_RDONLY);
	if (fd == -1)
		return (0);
	str = read_and_join(fd);
	if (!parce_the_map(str, cub))
		return (0);
	free(str);
	return (1);
}
