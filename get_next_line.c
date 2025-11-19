/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hgao <hgao@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/02 17:14:13 by hgao              #+#    #+#             */
/*   Updated: 2025/11/18 19:28:39 by hgao             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*extract_line(char *s)
{
	size_t	i;
	char	*out;

	if (!s || !*s)
		return (NULL);
	i = 0;
	while (s[i] && s[i] != '\n')
		i++;
	out = (char *)malloc(i + (s[i] == '\n') + 1);
	if (!out)
		return (NULL);
	i = 0;
	while (s[i] && s[i] != '\n')
	{
		out[i] = s[i];
		i++;
	}
	if (s[i] == '\n')
		out[i++] = '\n';
	out[i] = '\0';
	return (out);
}

static char	*cut_stash(char *s)
{
	size_t	i;
	char	*rest;

	if (!s)
		return (NULL);
	i = 0;
	while (s[i] && s[i] != '\n')
		i++;
	if (!s[i])
		return (free(s), NULL);
	rest = ft_strdup(s + i + 1);
	return (free(s), rest);
}

static char	*read_to_stash(int fd, char *stash)
{
	ssize_t	r;
	char	*buf;

	buf = (char *)malloc((size_t)BUFFER_SIZE + 1);
	if (!buf)
		return (free(stash), NULL);
	r = 1;
	while (!ft_strchr(stash, '\n') && r > 0)
	{
		r = read(fd, buf, BUFFER_SIZE);
		if (r < 0)
			return (free(buf), free(stash), NULL);
		buf[r] = '\0';
		stash = gnl_strjoin(stash, buf);
		if (!stash)
			return (free(buf), NULL);
	}
	return (free(buf), stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_to_stash(fd, stash);
	if (!stash)
		return (NULL);
	line = extract_line(stash);
	if (!line)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	stash = cut_stash(stash);
	return (line);
}
