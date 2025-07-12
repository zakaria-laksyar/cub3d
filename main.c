/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 14:24:19 by zalaksya          #+#    #+#             */
/*   Updated: 2025/07/12 17:57:05 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i])
		i++;
	return (i);
}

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
	return (1);
}

int	parsing(char *file)
{
	int		fd;

	if (!check_file_name(file))
		return (0);
	fd = open(file, O_RDONLY);
	if (fd == -1)
		return (0);
	read_and_join(fd);
	return (1);
}

int	main(int ac, char **av)
{
	if (ac != 2)
		return (0);
	parsing(av[1]);
}
