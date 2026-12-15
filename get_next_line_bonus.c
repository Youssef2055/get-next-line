
#include "get_next_line_bonus.h"
#include <fcntl.h>
#include <stdio.h>

#ifndef MAX_FD
#define MAX_FD 1024
#endif

static char	*read_into_buf(int fd, char *buf)
{
	char	*str;
	ssize_t	num_byte;

	str = malloc(BUFFER_SIZE + 1);
	if (!str)
		return (free(buf), NULL);
	num_byte = 1;
	while (!ft_strchr(buf, '\n') && num_byte > 0)
	{
		num_byte = read(fd, str, BUFFER_SIZE);
		if (num_byte < 0)
		{
			free(buf);
			free(str);
			return (NULL);
		}
		str[num_byte] = '\0';
		buf = ft_strjoin(buf, str);
		if (!buf)
			return (free(str), NULL);
	}
	free(str);
	return (buf);
}

static char	*extract_line(const char *str)
{
	size_t	i;

	if (!str || str[0] == '\0')
		return (NULL);
	i = 0;
	while (str[i] && str[i] != '\n')
		i++;
	if (str[i] == '\n')
		i++;
	return (ft_substr(str, 0, i));
}

static char	*clean_buf(char *str)
{
	size_t	i;
	char	*rest;

	i = 0;
	while (str[i] && str[i] != '\n')
		i++;
	if (!str[i])
	{
		free(str);
		return (NULL);
	}
	rest = ft_substr(str, i + 1, ft_strlen(str) - (i + 1));
	free(str);
	return (rest);
}

char	*get_next_line(int fd)
{
	static char	*str[MAX_FD];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	str[fd] = read_into_buf(fd, str[fd]);
	if (!str[fd])
		return (NULL);
	line = extract_line(str[fd]);
	if (!line)
	{
		free(str[fd]);
		str[fd] = NULL;
		return (NULL);
	}
	str[fd] = clean_buf(str[fd]);
	return (line);
}