// /* ************************************************************************** */
// /*                                                                            */
// /*                                                        :::      ::::::::   */
// /*   get_next_line.c                                    :+:      :+:    :+:   */
// /*                                                    +:+ +:+         +:+     */
// /*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
// /*                                                +#+#+#+#+#+   +#+           */
// /*   Created: 2025/07/12 16:55:01 by zalaksya          #+#    #+#             */
// /*   Updated: 2025/10/26 14:35:02 by zalaksya         ###   ########.fr       */
// /*                                                                            */
// /* ************************************************************************** */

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

void	*free_ptrs(void **rest, void **buffer, void **line)
{
	if (rest && *rest)
	{
		free(*rest);
		*rest = NULL;
	}
	if (buffer && *buffer)
	{
		free(*buffer);
		*buffer = NULL;
	}
	if (line && *line)
	{
		free(*line);
		*line = NULL;
	}
	return (NULL);
}

char	*check_rest_or_read(int fd, char **s_rest)
{
	char	*buffer;
	char	*tmp;
	ssize_t	bytes;

	buffer = malloc(sizeof(char) * ((size_t)BUFFER_SIZE + 1));
	if (!buffer)
		return (free_ptrs((void **)s_rest, NULL, NULL));
	while (!ft_strchr(*s_rest, '\n'))
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes == -1)
			return (free_ptrs(NULL, (void **)&buffer, NULL));
		if (bytes == 0)
			break ;
		buffer[bytes] = '\0';
		tmp = ft_strjoin(*s_rest, buffer);
		if (!tmp)
			return (free_ptrs((void **)s_rest, (void **)&buffer, NULL));
		free(*s_rest);
		*s_rest = tmp;
	}
	free(buffer);
	if (bytes < 0)
		return (free_ptrs((void **)&s_rest, NULL, NULL));
	return (*s_rest);
}

char	*ft_get_line(char **s_rest)
{
	char	*line;
	char	*nlpos;
	char	*tmp;

	nlpos = ft_strchr(*s_rest, '\n');
	if (!nlpos)
		return (NULL);
	line = ft_substr(*s_rest, 0, nlpos - *s_rest + 1);
	if (!line)
		return (free_ptrs((void **)s_rest, NULL, NULL));
	tmp = ft_strdup(nlpos + 1);
	if (!tmp)
		return (free_ptrs((void **)s_rest, NULL, (void **)&line));
	free(*s_rest);
	*s_rest = tmp;
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*rest;
	char		*full_line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!rest)
		rest = ft_strdup("");
	if (!rest)
		return (NULL);
	if (!check_rest_or_read(fd, &rest))
		return (free_ptrs((void **)&rest, NULL, NULL));
	full_line = ft_get_line(&rest);
	if (!full_line && rest && *rest)
	{
		full_line = ft_strdup(rest);
		free_ptrs((void **)&rest, NULL, NULL);
		return (full_line);
	}
	if (!full_line)
		return (free_ptrs((void **)&rest, NULL, NULL));
	return (full_line);
}