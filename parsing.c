/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 09:45:31 by zalaksya          #+#    #+#             */
/*   Updated: 2025/07/13 12:00:55 by zalaksya         ###   ########.fr       */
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

int	read_and_join(int fd)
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

int sheft_byte(long n, int size)
{
	int i = 0;
	while(i < size)
	{
		n = n & (1 << i);
		i++;
	}
}
int sheft_nyte(long n, int size)
{
	unsigned	int var;
	int i = 0;
	while(i < size)
	{
		var |= (1 << n);
		i++;
	}
}
int prace_clors(char **s)
{
	int	i;
	long	n;

	i = 0;
	n = 0;
	while (s[i])
	{
		n = ft_atoi(s[i]);
		if (n > 255 || n < 0)
			return (0);
		sheft_bytes(n);
		sheft_nytes(n);
		i++;
	}
	i = 0;
	
}

int check_direction_and_color(char **str)
{
	int		fd;
	char	*s;

	if (!ft_strcmp(str[0], "NO") || !ft_strcmp(str[0], "SO") || !ft_strcmp(str[0], "WE") || !ft_strcmp(str[0], "EA"))
	fd = open(str[1], O_RDONLY);
	if (fd < 0)
		return (0);
	close(fd);
	if (!ft_strcmp(str[0], "F") || !ft_strcmp(str[0], "C"))
	{
		if (ft_check(str[1], ' '))
			return (0);
		s = ft_split(str[1], ',');
		if (s[4] != NULL)
			return (0);
		parce_colors(s);
	}
}
int parce_the_map(char **str)
{
	char	*s;
	int		i;

	i = 0;
	while (str[i])
	{
		s = ft_split(str[i], ' ');
		if (!check_direction_and_color(s))
			return (0);
	}
	
}

int	parsing(char *file)
{
	char	*str;
	int		fd;

	if (!check_file_name(file))
		return (0);
	fd = open(file, O_RDONLY);
	if (fd == -1)
		return (0);
	str = read_and_join(fd);
	parce_the_map(str);
	return (1);
}