/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 16:55:01 by zalaksya          #+#    #+#             */
/*   Updated: 2025/10/20 15:25:34 by zalaksya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

char	*ft_strchr(const char *s, int c)
{
	size_t	i;

	if (!s)
		return (NULL);
	i = 0;
	while (s[i])
	{
		if (s[i] == (char)c)
			return ((char *)&s[i]);
		i++;
	}
	if ((char )c == s[i])
		return ((char *)&s[i]);
	return (NULL);
}

char	*ft_stor_pointer(char *save)
{
	char	*rest;
	char	*n_p;

	if (!save)
		return (NULL);
	n_p = ft_strchr(save, '\n');
	if (!n_p)
		return (free(save), NULL);
	rest = ft_strdup(n_p + 1);
	free(save);
	return (rest);
}

char	*ft_return_line(char **save)
{
	char	*line;
	char	*n_p;

	if (*save == NULL || **save == '\0')
		return (NULL);
	n_p = ft_strchr(*save, '\n');
	line = ft_substr(*save, 0, n_p - *save + 1);
	if (!line)
		return (free(*save), *save = NULL, NULL);
	return (line);
}

char	*ft_read_and_join(int fd, char **save)
{
	int		r_byte;
	char	*stored;

	r_byte = 1;
	stored = malloc((size_t)BUFFER_SIZE + 1);
	if (!stored)
		return (free(*save), *save = NULL, NULL);
	while (!ft_strchr(*save, '\n') && r_byte)
	{
		r_byte = read(fd, stored, BUFFER_SIZE);
		if (r_byte < 0)
			return (free(*save), *save = NULL, free(stored), NULL);
		stored[r_byte] = '\0';
		*save = ft_strjoin(*save, stored);
		if (!*save)
			return (free(*save), *save = NULL, free(stored), NULL);
	}
	free(stored);
	return (*save);
}

char	*get_next_line(int fd)
{
	char		*line;
	static char	*save;
	
	if (fd == -2)
		return  (free(save), save = NULL , NULL);
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	save = ft_read_and_join(fd, &save);
	if (!save)
		return (free(save), save = NULL, NULL);
	line = ft_return_line(&save);
	save = ft_stor_pointer(save);
	return (line);
}
