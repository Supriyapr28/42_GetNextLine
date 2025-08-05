/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spaipur- <spaipur-@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/27 11:22:19 by spaipur-          #+#    #+#             */
/*   Updated: 2025/08/05 16:11:30 by spaipur-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// #include "get_next_line.h"

// size_t	ft_strlen(const char *s)
// {
// 	size_t	len;

// 	len = 0;
// 	if (!s)
// 		return (len);
// 	while (*s++)
// 		len++;
// 	return (len);
// }

// char	*ft_strjoin(char *s1, const char *s2)
// {
// 	char	*str;
// 	char	*ptr;

// 	str = (char *)malloc(sizeof(char) * (ft_strlen(s1) + ft_strlen(s2) + 1));
// 	if (!str)
// 		return (NULL);
// 	ptr = str;
// 	if (s1)
// 	{
// 		while (*s1)
// 			*ptr++ = *s1++;
// 	}
// 	if (s2)
// 	{
// 		while (*s2)
// 			*ptr++ = *s2++;
// 	}
// 	*ptr++ = '\0';
// 	return (str);
// }

// char	*ft_strchr(const char *s, int findchar)
// {
// 	char	*str;

// 	str = (char *)s;
// 	while (*str)
// 	{
// 		if (*str == findchar)
// 			return (str);
// 		str++;
// 	}
// 	if (findchar == '\0')
// 		return (str);
// 	return (NULL);
// }
