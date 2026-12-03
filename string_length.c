/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string_length.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbellamn <sbellamn@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 15:37:50 by sbellamn          #+#    #+#             */
/*   Updated: 2026/12/02 22:32:00 by sbellamn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* Calculates the length of a null-terminated string. */

#include "pipex.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}
