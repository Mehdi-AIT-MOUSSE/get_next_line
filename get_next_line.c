/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-mou <mait-mou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 13:51:34 by mait-mou          #+#    #+#             */
/*   Updated: 2025/11/26 12:27:40 by mait-mou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static	int	newline(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}

static	int	read_join(int fd, ssize_t *v, char **line)
{
	char	*tmp;
	char	*buff;

	buff = malloc(((size_t)BUFFER_SIZE + 1) * sizeof(char));
	if (!buff)
		return (0);
	while (newline(*line) == -1 && *v > 0)
	{
		*v = read(fd, buff, BUFFER_SIZE);
		if (*v < 0)
		{
			free(buff);
			return (0);
		}
		buff[*v] = 0;
		tmp = *line;
		*line = ft_strjoin(*line, buff);
		free(tmp);
		if (!*line)
		{
			free(buff);
			return (0);
		}
	}
	return (free(buff), 1);
}

static	int	helperf(char **line, char **rest, ssize_t v)
{
	char	*new_rest;
	int		idx;

	idx = newline(*line);
	if (idx >= 0)
	{
		new_rest = ft_strdup(&(*line)[++idx]);
		if (!new_rest)
			return (0);
		(*line)[idx] = '\0';
		free(*rest);
		*rest = new_rest;
	}
	else if (v == 0)
	{
		free(*rest);
		*rest = NULL;
		if ((*line)[0] == '\0')
			return (0);
	}
	return (1);
}

static	void	*frees(char *line, char **rest)
{
	free(line);
	free(*rest);
	*rest = NULL;
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char	*rest;
	char		*line;
	ssize_t		v;

	v = 1;
	if (BUFFER_SIZE <= 0 || fd < 0)
		return (NULL);
	if (!rest)
		rest = ft_strdup("");
	line = ft_strdup(rest);
	if (!line)
		return (free(rest), NULL);
	if (!read_join(fd, &v, &line))
		return (frees(line, &rest));
	if (!helperf(&line, &rest, v))
		return (free(line), NULL);
	if (rest && *rest == '\0')
	{
		free(rest);
		rest = NULL;
	}
	return (line);
}
