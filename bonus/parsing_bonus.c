/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 09:45:31 by zalaksya          #+#    #+#             */
/*   Updated: 2025/11/05 11:33:12 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	read_and_parce(int fd, t_cub *cub)
{
	char	*line;
	char	*joined;

	joined = NULL;
	line = NULL;
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		if (!processe_line(line, cub, &joined))
			return (close(fd), free(line), free(joined), 0);
		free(line);
		line = NULL;
	}
	free(line);
	get_next_line(-2);
	close(fd);
	if (!check_elements_number(cub))
		return (free(joined),
			ft_putendl_fd("Error\n ➜ invalid elements number", 2), 0);
	if (!parce_map(joined, cub))
		return (0);
	find_width_height(cub);
	return (1);
}

int	ft_open(char *str)
{
	int	fd;

	fd = open(str, O_RDONLY);
	if (fd < 0)
		return (ft_putendl_fd("Error\n ➜ failed to open texture", 2), 0);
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

int	validate_map(char c)
{
	return (c == '1' || c == '0' || c == 'W'
		|| c == 'N' || c == 'S' || c == 'E'
		|| c == ' ' || c == '	');
}

int	parsing(char *file, t_cub *cub)
{
	int		fd;

	if (!check_file_name(file))
		return (ft_putendl_fd("Error\n ➜ invalid file name", 2), 0);
	fd = open(file, O_RDONLY);
	if (fd == -1)
		return (0);
	if (!read_and_parce(fd, cub))
		return (0);
	return (1);
}
