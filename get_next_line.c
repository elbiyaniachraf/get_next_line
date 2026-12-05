/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   get_next_line.c                                   :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: ael-biya <ael-biya@student.1337.ma>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/12/02 19:15:55 by ael-biya         #+#    #+#              */
/*   Updated: 2026/12/05 03:19:47 by ael-biya        ###   ########.fr        */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*ft_read(int fd, char *saved)
{
	char	*buf;
	ssize_t	n;

	n = 1;
	buf = malloc((size_t) BUFFER_SIZE + 1);
	if (!buf)
		n = -1;
	while (n > 0 && !ft_strchr(saved, '\n'))
	{
		n = read(fd, buf, BUFFER_SIZE);
		if (n < 0)
			break ;
		buf[n] = '\0';
		saved = ft_strjoin(saved, buf);
		if (!saved)
			break ;
	}
	free(buf);
	if (n < 0)
	{
		free(saved);
		saved = NULL;
	}
	return (saved);
}

static char	*ft_line(char *saved)
{
	char	*line;
	size_t	len;
	size_t	i;

	len = 0;
	while (saved[len] && saved[len] != '\n')
		len++;
	if (saved[len] == '\n')
		len++;
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (i < len)
	{
		line[i] = saved[i];
		i++;
	}
	line[len] = '\0';
	return (line);
}

static char	*ft_rest(char *saved)
{
	char	*rest;
	size_t	i;
	size_t	j;

	i = 0;
	while (saved[i] && saved[i] != '\n')
		i++;
	rest = NULL;
	if (saved[i] && saved[i + 1])
		rest = malloc(ft_strlen(saved) - i);
	if (rest)
	{
		j = 0;
		while (saved[++i])
			rest[j++] = saved[i];
		rest[j] = '\0';
	}
	free(saved);
	return (rest);
}

char	*get_next_line(int fd)
{
	static char	*saved;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	saved = ft_read(fd, saved);
	if (!saved || !*saved)
	{
		free(saved);
		saved = NULL;
		return (NULL);
	}
	line = ft_line(saved);
	if (!line)
	{
		free(saved);
		saved = NULL;
		return (NULL);
	}
	saved = ft_rest(saved);
	return (line);
}
