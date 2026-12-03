/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbellamn <sbellamn@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 21:15:07 by sbellamn          #+#    #+#             */
/*   Updated: 2026/12/02 22:32:00 by sbellamn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* Provides string comparison, copying, duplication and joining. */

#include "pipex.h"

int	ft_strncmp(char *s1, char *s2, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n && s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	if (i == n)
		return (0);
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

char	*ft_strdup(const char *s)
{
	size_t	len;
	size_t	i;
	char	*dup;

	if (!s)
		return (NULL);
	len = ft_strlen(s);
	dup = (char *)malloc(len + 1);
	if (!dup)
		return (NULL);
	i = 0;
	while (i < len)
	{
		dup[i] = s[i];
		i++;
	}
	dup[i] = '\0';
	return (dup);
}

size_t	ft_strlcat(char *dest, const char *src, size_t dsize)
{
	size_t	i;
	size_t	len_d;
	size_t	len_s;

	len_d = 0;
	len_s = 0;
	while (dest[len_d])
		len_d++;
	while (src[len_s])
		len_s++;
	if (dsize <= len_d)
		return (dsize + len_s);
	i = 0;
	while ((i + len_d + 1) < dsize && src[i])
	{
		dest[len_d + i] = src[i];
		i++;
	}
	dest[i + len_d] = '\0';
	return (len_d + len_s);
}

size_t	ft_strlcpy(char *dst, const char *src, size_t size)
{
	size_t	i;
	size_t	len;

	len = ft_strlen(src);
	i = 0;
	if (size > 0)
	{
		while (i < (size - 1) && src[i])
		{
			dst[i] = src[i];
			i++;
		}
		dst[i] = '\0';
	}
	return (len);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*join;
	size_t	len_1;
	size_t	len_2;

	if (!s1 || !s2)
		return (NULL);
	len_1 = ft_strlen(s1);
	len_2 = ft_strlen(s2);
	join = (char *)malloc(len_1 + len_2 + 1);
	if (!join)
		return (NULL);
	ft_strlcpy(join, s1, len_1 + len_2 + 1);
	ft_strlcat(join, s2, len_1 + len_2 + 1);
	return (join);
}
