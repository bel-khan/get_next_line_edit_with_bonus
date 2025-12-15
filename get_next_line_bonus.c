/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bel-khan <bel-khan@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/14 17:45:59 by bel-khan          #+#    #+#             */
/*   Updated: 2025/12/15 04:48:41 by bel-khan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*ft_joinbuf(char *buf, char *buffer)
{
	char	*temp;

	temp = ft_strjoin(buf, buffer);
	free(buf);
	return (temp);
}

char	*next_line(char *buffer)
{
	char	*line;
	int		i;
	int		j;

	i = 0;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (!buffer[i])
	{
		free (buffer);
		return (NULL);
	}
	line = ft_calloc(ft_strlen(buffer) - i, sizeof(char));
	if (!line)
		return (NULL);
	i++;
	j = 0;
	while (buffer[i])
		line[j++] = buffer[i++];
	free (buffer);
	return (line);
}

char	*lire_line(char *buffer)
{
	char	*line;
	int		i;
	int		j;

	if (!buffer)
		return (NULL);
	i = 0;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	line = ft_calloc(i + 2, sizeof(char));
	if (!line)
		return (NULL);
	i = 0;
	j = 0;
	while (buffer [i] && buffer[i] != '\n')
		line[j++] = buffer [i++];
	if (buffer[i] == '\n')
		line[j] = '\n';
	return (line);
}

char	*readf_line(int fd, char *buf)
{
	char	*tmp;
	char	*buffer;
	int		b_read;

	if (!buf)
		buf = ft_calloc(1, 1);
	buffer = ft_calloc(BUFFER_SIZE + 1, 1);
	if (!buffer)
		return (NULL);
	while (!ft_strchr(buf, '\n'))
	{
		b_read = read(fd, buffer, BUFFER_SIZE);
		if (b_read < 0)
			return (free(buffer), free(buf), NULL);
		if (b_read == 0)
			break ;
		buffer[b_read] = '\0';
		tmp = buf;
		buf = ft_strjoin(buf, buffer);
		free(tmp);
	}
	free(buffer);
	if (buf && buf[0] == '\0')
		return (free(buf), NULL);
	return (buf);
}

char	*get_next_line(int fd)
{
	static char	*buffer[OPEN_MAX];
	char		*line;

	if (fd < 0 || fd >= OPEN_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	buffer[fd] = readf_line(fd, buffer[fd]);
	if (!buffer[fd])
	{
		buffer[fd] = NULL;
		return (NULL);
	}
	line = lire_line(buffer[fd]);
	buffer[fd] = next_line(buffer[fd]);
	return (line);
}
