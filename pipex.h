/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbellamn <sbellamn@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 19:57:17 by sbellamn          #+#    #+#             */
/*   Updated: 2026/12/02 22:32:00 by sbellamn         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* Declares shared functions and system headers for pipex. */

#ifndef PIPEX_H
# define PIPEX_H

# include <errno.h>
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/wait.h>
# include <unistd.h>

char	**ft_split(char const *s, char c);
int		ft_strncmp(char *s1, char *s2, size_t n);
size_t	ft_strlen(const char *s);
size_t	ft_strlcpy(char *dst, const char *src, size_t size);
size_t	ft_strlcat(char *dest, const char *src, size_t dsize);
char	*ft_strjoin(char const *s1, char const *s2);
char	*ft_strdup(const char *s);

void	execute_command(char *av_cmd, char **envp);
#endif
