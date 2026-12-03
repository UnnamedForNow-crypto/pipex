/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string_split.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbellamn <sbellamn@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 16:39:06 by sbellamn          #+#    #+#             */
/*   Updated: 2026/12/02 22:32:00 by sbellamn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* Splits strings into allocated words and handles allocation failures. */

#include "pipex.h"

static int	count_words(char const *s, char c)
{
	int	count;

	count = 0;
	while (*s)
	{
		while (*s == c)
			s++;
		if (*s)
			count++;
		while (*s && *s != c)
			s++;
	}
	return (count);
}

static char	*duplicate_word(const char *s, int len)
{
	char	*word;
	int		i;

	word = malloc(len + 1);
	if (!word)
		return (NULL);
	i = 0;
	while (i < len)
	{
		word[i] = s[i];
		i++;
	}
	word[i] = '\0';
	return (word);
}

static char	*allocate_word(char **av, const char *start, int len, int i)
{
	char	*word;

	word = duplicate_word(start, len);
	if (!word)
	{
		while (--i >= 0)
			free(av[i]);
		free(av);
		return (NULL);
	}
	return (word);
}

static char	**populate_split(char **av, const char *s, char c)
{
	int			i;
	int			len;
	const char	*start;
	char		*word;

	i = 0;
	while (*s)
	{
		while (*s == c)
			s++;
		if (!*s)
			break ;
		start = s;
		len = 0;
		while (*s && *s != c)
		{
			s++;
			len++;
		}
		word = allocate_word(av, start, len, i);
		if (!word)
			return (NULL);
		av[i] = word;
		i++;
	}
	av[i] = NULL;
	return (av);
}

char	**ft_split(char const *s, char c)
{
	char	**split;
	int		word_count;

	if (!s || !s[0])
	{
		split = malloc(sizeof(char *));
		if (split)
			split[0] = NULL;
		return (split);
	}
	word_count = count_words(s, c);
	split = malloc(sizeof(char *) * (word_count + 1));
	if (!split)
		return (NULL);
	if (!populate_split(split, s, c))
		return (NULL);
	return (split);
}
