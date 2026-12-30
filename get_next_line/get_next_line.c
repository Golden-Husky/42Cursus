/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rsangjan <rsangjan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 03:05:18 by rsangjan          #+#    #+#             */
/*   Updated: 2026/12/29 04:00:24 by rsangjan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*free_both(char *a, char *b)
{
	free(a);
	free(b);
	return (NULL);
}

static char	*extract_line(char *stash)
{
	char	*new_line;
	size_t	line_len;
	char	*line;
	size_t	i;

	new_line = ft_strchr(stash, '\n');
	if (new_line != NULL)
		line_len = (new_line - stash) + 1;
	else
		line_len = ft_strlen(stash);
	line = malloc(line_len + 1);
	if (line == NULL)
		return (NULL);
	i = 0;
	while (i < line_len)
	{
		line[i] = stash[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

static char	*read_to_stash(int fd, char *stash)
{
	ssize_t	byte_read;
	char	*buffer;
	char	*joined;

	buffer = malloc(BUFFER_SIZE + 1);
	if (buffer == NULL)
		return (free_both(stash, NULL));
	while (ft_strchr(stash, '\n') == NULL)
	{
		byte_read = read(fd, buffer, BUFFER_SIZE);
		if (byte_read == -1)
			return (free_both(stash, buffer));
		if (byte_read == 0)
			break ;
		buffer[byte_read] = '\0';
		joined = ft_strjoin(stash, buffer);
		if (joined == NULL)
			return (free_both(stash, buffer));
		free(stash);
		stash = joined;
	}
	free(buffer);
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*rest;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (stash == NULL)
	{
		stash = ft_strdup("");
		if (stash == NULL)
			return (NULL);
	}
	stash = read_to_stash(fd, stash);
	if (stash == NULL)
		return (NULL);
	if (stash[0] == '\0')
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	line = extract_line(stash);
	if (line == NULL)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	rest = ft_strdup(stash + ft_strlen(line));
	if (rest == NULL)
	{
		free(line);
		free(stash);
		stash = NULL;
		return (NULL);
	}
	free(stash);
	stash = rest;
	return (line);
}
