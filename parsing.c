/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: zalaksya <zalaksya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/13 09:45:31 by zalaksya          #+#    #+#             */
/*   Updated: 2025/07/20 11:59:55 by zalaksya         ###   ########.fr       */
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

// int check_line(char *str)
// {
// 	int	i;

// 	i = 0;
// 	while (str[i] && str[i] != '\n')
// 	{
// 		if(!validate_map(str[i]))
// 			return (ft_putendl_fd("Error : invalid map", 2), 0);
// 		i++;
// 	}
// 	return (1);
// }
int start_map(char *str)
{
	int	i;

	i = 0;
	while (str[i] && str[i] != '\n')
	{
		if (!validate_map(str[i]))
		{
			return (0);
		}
		i++;
	}
	return (1);
		
}

int simple_check(char *str)
{
	if (!is_direction(str) && !is_color(str))
		return (0);
	return (1);
}


int join_map(char *str, char **joined)
{
	char *tmp = NULL;
	if (start_map(str))
	{
		tmp = ft_strjoin(*joined, str);
		free(*joined);
		*joined = tmp;
		return (1);
	}
	return (ft_putendl_fd("Error : invalid map", 2), 0);
}

int check_before_parce(char *str, int *flag)
{
	int	i;

	char *key;
	if (!ft_strcmp(str , "\n") && !flag)
		return (1);
	i = 0;
	key = extract_key(str, &i);
	if (!start_map(str) && !simple_check(key))
		return (ft_putendl_fd("Error : inbalid map", 2), 0);
	free(key);
	key = NULL;
	if (!flag && start_map(str))
		*flag = 1;
	return (2);
}
int	processe_line(char *str, t_cub *cub, char **joined)
{
	char *key;
	char *value;
	int	i;
	static int flag;
	i = 0;

	int  res;
	
	res = check_before_parce(str, &flag);
	if (res == 1 || res == 0)
		return (res);
	if (!ft_strcmp(str , "\n") && !flag)
		return (1);
	key = extract_key(str, &i);
	i = 0;
	if (!start_map(str) && !simple_check(key))
		return (ft_putendl_fd("Error : inbalid map", 2), 0);
	free(key);
	key = NULL;
	if (!flag && start_map(str))
		flag = 1;
	if (!flag)
	{
		str = ft_strtrim(str  , " 	\n");
		key = extract_key(str, &i);
		simple_check(key);
		value = extract_value(str, &i);
		if (is_direction(key))
		{
			if (!parce_direction(key, value, cub))
				return (0);
		}
		if (is_color(key))
		{
			
			if (count_word(value , ' ') != 1)
				return (ft_putendl_fd("Eroor : invalid argument", 2), 0);
			if (!parce_colors(key , value, cub))
				return (0);
		}
	}
	if (flag)
		if (!join_map(str, joined))
			return (0);
	return (1);
}

char *read_and_join(int fd, t_cub *cub)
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
		if (!processe_line(line, cub, &joined))
			return (NULL);
		free(line);
		line = NULL;
	}
	printf("%s", joined);
	close(fd);
	return (ft_strdup(""));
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

int validate_map(char c)
{
	return (c == '1' || c == '0' || c == 'W'
		|| c == 'N' || c == 'S' || c == 'E'
		|| c == ' ' || c == '	');
}

int check_lines(char *str)
{
	int	i;

	i = 0;
	while (str[i] && str[i] != '\n')
	{
		if(!validate_map(str[i]))
			return (ft_putendl_fd("Error : invalid map", 2), 0);
		i++;
	}
	return (1);
}

int check_map(char *str, int *i)
{
	while (str[*i])
	{
		if (!check_lines(str))
			return (0);
		(*i)++;
	}
	return (1);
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
	str = read_and_join(fd, cub);
	if (!str)
		return (0);
	// if (!parce_the_map(str, cub))
	// 	return (0);
	free(str);
	return (1);
}
