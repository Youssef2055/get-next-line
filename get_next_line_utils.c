/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yobelkha <yobelkha@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:12:12 by yobelkha          #+#    #+#             */
/*   Updated: 2026/12/06 23:04:26 by yobelkha         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i])
		i++;
	return (i);
}

char	*ft_strchr(const char *str, char c)
{
	int	i;

	if (!str)
		return (NULL);
	i = 0;
	while (str[i])
	{
		if (str[i] == (char)c)
			return ((char *)&str[i]);
		i++;
	}
	if ((char)c == '\0')
		return ((char *)&str[i]);
	return (NULL);
}

static void	ft_copy(char *str, const char *s, size_t *i)
{
	size_t	j;

	j = 0;
	while (s[j])
	{
		str[*i] = s[j];
		(*i)++;
		j++;
	}
}

char	*ft_strjoin(char *s1, const char *s2)
{
	size_t	i;
	char	*str;

	if (!s1)
	{
		s1 = malloc(1);
		if (!s1)
			return (NULL);
		s1[0] = '\0';
	}
	if (!s2)
		return (free(s1), NULL);
	str = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (!str)
		return (free(s1), NULL);
	i = 0;
	ft_copy(str, s1, &i);
	ft_copy(str, s2, &i);
	str[i] = '\0';
	free(s1);
	return (str);
}

char	*ft_substr(const char *s, unsigned int start, size_t len)
{
	size_t	i;
	size_t	l;
	size_t	sub_l;
	char	*str;

	if (!s)
		return (NULL);
	l = ft_strlen(s);
	if (start >= l)
		len = 0;
	else if (len > l - start)
		len = l - start;
	sub_l = len;
	str = malloc(sub_l + 1);
	if (!str)
		return (NULL);
	i = 0;
	while (i < len)
	{
		str[i] = s[start];
		i++;
		start++;
	}
	str[i] = '\0';
	return (str);
}

// int main(void)line
// {
// 	char *s;
// 	s = "hello youssef";
// 	char c = '\n';
// 	char *re;
// 	re = ft_strchr(s, c);
// 	printf("the result is : %s", re);
// }
