/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: loandria <loandria@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/19 13:46:00 by loandria          #+#    #+#             */
/*   Updated: 2026/04/13 18:29:09 by loandria         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*find_new_line(int fd, char *stash)
{
	char	*buf;
	char	*joined;
	ssize_t	f_read;

	f_read = 1;
	buf = malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (!buf)
		return (free(stash), NULL);
	while (!ft_strchr(stash, '\n') && f_read > 0)
	{
		f_read = read(fd, buf, BUFFER_SIZE);
		if (f_read < 0)
			return (free(buf), free(stash), NULL);
		buf[f_read] = '\0';
		joined = ft_strjoin(stash, buf);
		free(stash);
		stash = joined;
		if (!stash)
			return (free(buf), NULL);
	}
	return (free(buf), stash);
}

static char	*extract_new_line(char *str)
{
	char	*ptr;
	int		len;

	if (!str || str[0] == '\0')
		return (NULL);
	ptr = ft_strchr(str, '\n');
	if (ptr)
	{
		len = ptr - str + 1;
		return (ft_substr(str, 0, len));
	}
	else
		return (ft_strdup(str));
}

static char	*extract_stash(char *content)
{
	char	*ptr;
	char	*new_stash;

	if (!content)
		return (NULL);
	ptr = ft_strchr(content, '\n');
	if (ptr)
	{
		if (*(ptr + 1) == '\0')
			return (NULL);
		new_stash = ft_strdup(ptr + 1);
		return (new_stash);
	}
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char	*stash[1024];
	char		*line;
	char		*content;
	char		*new_stash;

	if (fd < 0 || BUFFER_SIZE <= 0)
	{
		free(stash[fd]);
		stash[fd] = NULL;
		return (NULL);
	}
	stash[fd] = find_new_line(fd, stash[fd]);
	content = stash[fd];
	if (!content)
		return (NULL);
	if (content[0] == '\0')
		return (free(content), stash[fd] = NULL, NULL);
	line = extract_new_line(content);
	if (!line)
		return (free(content), stash[fd] = NULL, NULL);
	new_stash = extract_stash(content);
	free(content);
	stash[fd] = new_stash;
	return (line);
}
