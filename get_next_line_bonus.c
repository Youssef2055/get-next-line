/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yobelkha <yobelkha@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 21:30:46 by yobelkha          #+#    #+#             */
/*   Updated: 2026/12/16 00:15:44 by yobelkha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"
#include <fcntl.h>

#ifndef MAX_FD
# define MAX_FD 1024
#endif

static char	*read_into_buf(int fd, char *str)
{
	char	*buf;
	ssize_t	num_byte;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (free(str), NULL);
	num_byte = 1;
	while (!ft_strchr(str, '\n') && num_byte > 0)
	{
		num_byte = read(fd, buf, BUFFER_SIZE);
		if (num_byte < 0)
		{
			free(str);
			free(buf);
			return (NULL);
		}
		buf[num_byte] = '\0';
		str = ft_strjoin(str, buf);
		if (!str)
			return (free(buf), NULL);
	}
	free(buf);
	return (str);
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

static char	*clean_str(char *str)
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
	str[fd] = clean_str(str[fd]);
	return (line);
}

// int	main(void)
// {
// 	int		fd1;
// 	int		fd2;
// 	int		fd3;
// 	char	*s;
// 	char	*x;
// 	char	*z;

// 	fd1 = open("test1.txt", O_RDONLY);
// 	fd2 = open("test2.txt", O_RDONLY);
// 	fd3 = open("test3.txt", O_RDONLY);
// 	if (fd1 < 0 || fd2 < 0 || fd3 < 0)
// 	{
// 		printf("error happened\n");
// 		return (1);
// 	}
// 	printf("successful///\n");
// 	while (1)
// 	{
// 		s = get_next_line(fd1);
// 		x = get_next_line(fd2);
// 		z = get_next_line(fd3);
// 		if (!s && !x && !z)
// 			break ;
// 		if (s)
// 		{
// 			printf("fd1: %s", s);
// 			free(s);
// 		}
// 		if (x)
// 		{
// 			printf("fd2: %s", x);
// 			free(x);
// 		}
// 		if (z)
// 		{
// 			printf("fd3: %s", z);
// 			free(z);
// 		}
// 	}
// 	close(fd1);
// 	close(fd2);
// 	close(fd3);
// 	return (0);
// }
