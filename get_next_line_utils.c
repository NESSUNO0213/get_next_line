/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hgao <hgao@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/02 17:13:27 by hgao              #+#    #+#             */
/*   Updated: 2025/11/02 17:13:31 by hgao             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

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

char	*ft_strchr(const char *s, int c)
{
	size_t	i;

	if (!s)
		return (NULL);
	i = 0;
	while (s[i])
	{
		if (s[i] == (char)c)
			return ((char *)(s + i));
		i++;
	}
	if ((char)c == '\0')
		return ((char *)(s + i));
	return (NULL);
}

char	*ft_strdup(const char *s1)
{
	size_t	len;
	size_t	i;
	char	*out;

	if (!s1)
		return (NULL);
	len = ft_strlen(s1);
	out = (char *)malloc(len + 1);
	if (!out)
		return (NULL);
	i = 0;
	while (i < len)
	{
		out[i] = s1[i];
		i++;
	}
	out[i] = '\0';
	return (out);
}

char	*gnl_strjoin(char *s1, const char *s2)
{
	size_t	l1;
	size_t	l2;
	size_t	i;
	size_t	j;
	char	*out;

	l1 = ft_strlen(s1);
	l2 = ft_strlen(s2);
	out = (char *)malloc(l1 + l2 + 1);
	if (!out)
		return (free(s1), NULL);
	i = 0;
	while (i < l1)
	{
		out[i] = s1[i];
		i++;
	}
	j = 0;
	while (j < l2)
		out[i++] = s2[j++];
	out[i] = '\0';
	return (free(s1), out);
}
