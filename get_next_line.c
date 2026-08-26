/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ahusaino <ahusaino@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/24 17:01:34 by ahusaino          #+#    #+#             */
/*   Updated: 2026/08/25 18:52:27 by ahusaino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	newline_search(char *str)
{
	size_t	i;

	i = 0;
	if (str == NULL)
		return (0);
	while (str[i] != '\0')
	{
		if (str[i] == SEPERATOR)
			return (1);
		i++;
	}
	return (0);
}

static char	*fill_line(char *line, int fd)
{
	char		*buf;
	long long	bytes_read;

	buf = ft_calloc(BUFFER_SIZE + 1, sizeof(char));
	if (!buf)
		return (free(line), NULL);
	bytes_read = 1;
	while (!newline_search(line) && bytes_read > 0)
	{
		bytes_read = read(fd, buf, BUFFER_SIZE);
		if (bytes_read == 0)
			return (free(buf), line);
		if (bytes_read == -1)
		{
			free(buf);
			free(line);
			return (NULL);
		}
		buf[bytes_read] = '\0';
		line = ft_strjoin(line, buf);
		if (!line)
			return (free(buf), NULL);
		ft_bzero(buf, BUFFER_SIZE);
	}
	return (free(buf), line);
}

static char	*extr_line(char *line)
{
	size_t	i;
	char	*ret_line;

	i = 0;
	if (!line || !line[i])
		return (NULL);
	while (line[i] && line[i] != SEPERATOR)
		i++;
	if (line[i] == SEPERATOR)
		i++;
	ret_line = ft_calloc(i + 1, sizeof(char));
	if (!ret_line)
		return (NULL);
	i = 0;
	while (line[i] && line[i] != SEPERATOR)
	{
		ret_line[i] = line[i];
		i++;
	}
	if (line[i] == SEPERATOR)
		ret_line[i++] = '\n';
	return (ret_line);
}

static char	*trim_line(char *oldline)
{
	size_t	i;
	size_t	j;
	char	*new_line;

	i = 0;
	while (oldline[i] && oldline[i] != SEPERATOR)
		i++;
	if (!oldline[i])
	{
		free(oldline);
		return (NULL);
	}
	i++;
	new_line = ft_calloc(ft_strlen(oldline) + 1, sizeof(char));
	if (!new_line)
	{
		free(oldline);
		return (NULL);
	}
	j = 0;
	while (oldline[i])
		new_line[j++] = oldline[i++];
	free(oldline);
	return (new_line);
}

char	*get_next_line(int fd)
{
	static char	*line;
	char		*retline;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	line = fill_line(line, fd);
	if (!line)
		return (NULL);
	retline = extr_line(line);
	if (!retline)
	{
		free(line);
		line = NULL;
		return (NULL);
	}
	line = trim_line(line);
	return (retline);
}
