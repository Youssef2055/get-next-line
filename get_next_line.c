/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yobelkha <yobelkha@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:27:49 by yobelkha          #+#    #+#             */
/*   Updated: 2026/12/14 05:16:06 by yobelkha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>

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
	static char	*str;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	str = read_into_buf(fd, str);
	if (!str)
		return (NULL);
	line = extract_line(str);
	if (!line)
	{
		free(str);
		str = NULL;
		return (NULL);
	}
	str = clean_str(str);
	return (line);
}

// int	main(void)
// {
// 	int		fd1;
// 	int		fd2;
// 	int		fd3;
// 	char	*s;
// 	char	*x;
// 	char	*y;
// 	char	*z;
// 	char	*t;

// 	fd1 = open("test1.txt", O_CREAT | O_RDWR, 0644);
// 	fd2 = open("test2.txt", O_CREAT | O_RDWR, 0644);
// 	fd3 = open("test3.txt", O_CREAT | O_RDWR, 0644);

// 	printf("%d\n", fd1);
// 	printf("%d\n", fd2);
// 	printf("%d\n", fd3);
// 	if (fd1 < 0 || fd2 < 0 || fd3 < 0)
// 	{
// 		printf("error happend\n");
// 		return (1);
// 	}
// 	else
// 	{
// 		printf("succssfull///\n");
// 		s = get_next_line(fd1);
// 		printf("%s", s);
// 		free(s);
// 		x = get_next_line(fd2);
// 		printf("%s", x);
// 		free(x);
// 		z = get_next_line(fd3);
// 		printf("%s", z);
// 		free(z);
// 		t = get_next_line(fd1);
// 		printf("%s", t);
// 		free(t);
// 		y = get_next_line(fd2);
// 		printf("%s", y);
// 		free(y);
// 	}
// 	close(fd1);
// 	close(fd2);
// 	close(fd3);
// }
