/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mabenaya <mabenaya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 23:44:04 by mabenaya          #+#    #+#             */
/*   Updated: 2025/11/21 00:15:12 by mabenaya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

char	*ft_strchr(const char *s, int c)
{
	while (*s)
	{
		if (*s == (char)c)
			return ((char *)s);
		s++;
	}
	return (NULL);
}

char	*newline_finder(int fd, char *buff, char *strr)
{
	ssize_t	bytes;

	bytes = 1;
	while (bytes > 0)
	{
		if (buff && ft_strchr(buff, '\n'))
			break ;
		bytes = read(fd, strr, BUFFER_SIZE);
		if (bytes < 0)
			return (free(buff), free(strr), buff = NULL);
		if (bytes == 0)
			break ;
		strr[bytes] = '\0';
		buff = ft_strjoin_free(buff, strr);
		if (!buff)
			return (free(strr), NULL);
	}
	free(strr);
	return (buff);
}

char	*getsline_fixbuff(char *line)
{
	char	*buff;
	int		i;

	if (!line)
		return (NULL);
	i = 0;
	while (line[i] != '\n' && line[i])
		i++;
	buff = ft_substr(line, i + 1, ft_strlen(line) - i);
	if (!buff)
		return (free(line), NULL);
	if (line[i])
		line[i + 1] = '\0';
	return (buff);
}

char	*get_next_line(int fd)
{
	static char	*buff[1024];
	char		*line;
	char		*strr;

	if (fd < 0 || BUFFER_SIZE <= 0 || BUFFER_SIZE >= INT_MAX || fd > 1024)
		return (NULL);
	strr = malloc(BUFFER_SIZE + 1);
	if (!strr)
		return (free(buff[fd]), buff[fd] = NULL);
	strr[0] = 0;
	line = newline_finder(fd, buff[fd], strr);
	buff[fd] = NULL;
	if (!line)
		return (free(buff[fd]), NULL);
	buff[fd] = getsline_fixbuff(line);
	if (!line[0])
		return (free(buff[fd]), free(line), buff[fd] = NULL);
	return (line);
}
