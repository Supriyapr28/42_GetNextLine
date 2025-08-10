/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spaipur- <spaipur-@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/27 11:22:19 by spaipur-          #+#    #+#             */
/*   Updated: 2025/07/31 19:03:32 by spaipur-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	char		*d;
	const char	*s;
	size_t		i;

	if (!dst && !src)
		return (NULL);
	d = (char *)dst;
	s = (const char *)src;
	i = 0;
	while (i < n)
	{
		d[i] = s[i];
		i++;
	}
	return (dst);
}

char	*ft_str_join(char *s1, char *s2, int *index, int *full_len)
{
	char	*str;
	int		i;
	int		j;

	str = (char *)malloc(sizeof(char) * (ft_strlen(s2) + ft_strlen(s1) + 1));
	if (!str)
		return (NULL);
	i = 0;
	while (s1 && s1[i])
	{
		if (s1[i] == '\n' && *index == -1)
			*index = i;
		str[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2 && s2[j])
	{
		if (s2[j] == '\n' && *index == -1)
			*index = i;
		str[i++] = s2[j++];
	}
	str[i] = '\0';
	*full_len = i;
	return (str);
}

size_t	ft_strlen(const char *s)
{
	int	len;

	len = 0;
	if (!s)
		return (len);
	while (*s++)
		len++;
	return (len);
}

char	*free_n_ret_null(char **p1, char **p2)
{
	if (p1)
	{
		if (*p1)
			free(*p1);
		*p1 = NULL;
	}
	if (p2)
	{
		if (*p2)
			free(*p2);
		*p2 = NULL;
	}
	return (NULL);
}
