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

int sheft_bytes(long n, int size)
{
	int i = 0;
	while(i < size)
	{
		n = n & (1 << i);
		i++;
	}
	return (n);
}
int sheft_nyte(long n, int size)
{
	unsigned	int var;
	int i = 0;
	var = 0;
	while(i < size)
	{
		var |= (1 << n);
		i++;
	}
	return (n);
}

int	parce_colors(char **s)
{
	puts("jwvgfuwefwefvweiyfdhwefwegdue");
	int	i;
	long	n;

	i = 0;
	n = 0;
	while (s[i])
	{
		n = ft_atoi(s[i]);
		if (n > 255 || n < 0)
			return (0);
		sheft_bytes(n, 0);
		sheft_nyte(n, 0);
		i++;
	}
	i = 0;
	return (1);
}

int	check_direction_and_color(char *str)
{
	// int		fd;
	char	**s;
	char	**b;

	// fd = 0;
	s = NULL;
	int i =0;
	b = NULL;
	b = ft_split(str, ' ');
	while (b[i])
	{
		
		
		// if (!ft_strcmp(b[0], "NO") || !ft_strcmp(b[0], "SO") || !ft_strcmp(b[0], "WE") || !ft_strcmp(b[0], "EA"))
		// fd = open(b[1], O_RDONLY);
		// if (fd < 0)
		// 	return (0);
		// close(fd);
		if (!ft_strcmp(b[i], "F") || !ft_strcmp(b[i], "C"))
		{
			puts("weee");
			if (ft_check(b[i + 1], ' ') && count_word(b[i + 1], ','))
				return (puts("ay ay "), 0);
			s = ft_split(b[1], ',');
			if (s[4] != NULL)
				return (puts("WA"), exit(1), 0);
			parce_colors(s);
		}
		i++;
	}
		return (1);
}

int parce_the_map(char *str)
{
	char	**s;
	int		i;

	i = 0;
	s = ft_split(str, '\n');
	while (s[i])
	{
		
		if (!check_direction_and_color(s[i]))
			return (ft_free(s), 0);
		i++;
	}

	return (ft_free(s), 0);
	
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
	free(str);
	return (1);
}