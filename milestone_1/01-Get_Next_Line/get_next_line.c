/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spaipur- <spaipur-@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/27 11:00:44 by spaipur-          #+#    #+#             */
/*   Updated: 2025/08/05 16:12:44 by spaipur-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include "get_next_line.h"

size_t	ft_strlen(const char *s)
{
	size_t	len;

	len = 0;
	if (!s)
		return (len);
	while (*s++)
		len++;
	return (len);
}

char	*ft_strjoin(char *s1, const char *s2)
{
	char	*str;
	char	*ptr;

	str = (char *)malloc(sizeof(char) * (ft_strlen(s1) + ft_strlen(s2) + 1));
	if (!str)
		return (NULL);
	ptr = str;
	if (s1)
	{
		while (*s1)
			*ptr++ = *s1++;
	}
	if (s2)
	{
		while (*s2)
			*ptr++ = *s2++;
	}
	*ptr++ = '\0';
	return (str);
}

char	*ft_strchr(const char *s, int findchar)
{
	char	*str;

	str = (char *)s;
	while (*str)
	{
		if (*str == findchar)
			return (str);
		str++;
	}
	if (findchar == '\0')
		return (str);
	return (NULL);
}
char	*ft_join_n_free(char *buffer, char *new_buf)
{
	char	*str;

	str = ft_strjoin(buffer, new_buf);
	if (buffer)
		free(buffer);
	return (str);
}

char	*read_file(int fd, char *buffer)
{
	char	*temp_buf;
	int		bytes_read;

	temp_buf = (char *)malloc(sizeof(char) * BUFFER_SIZE + 1);
	if (!temp_buf)
		return (NULL);
	while (1)
	{
		bytes_read = read(fd, temp_buf, BUFFER_SIZE);
		if (bytes_read == 0)
			break ;
		else if (bytes_read < 0)
		{
			if (buffer)
				free(buffer);
			free(temp_buf);
			return (NULL);
		}
		temp_buf[bytes_read] = '\0';
		buffer = ft_join_n_free(buffer, temp_buf);
		if (ft_strchr(buffer, '\n'))
			break ;
	}
	free(temp_buf);
	return (buffer);
}

char	*ft_save_line(char *buffer)
{
	char	*line;
	int		i;
	int		j;

	i = 0;
	j = 0;
	while (buffer[i] && buffer[i] != '\n')
		i++;
	if (!buffer[i])
	{
		free(buffer);
		return (NULL);
	}
	line = (char *)malloc(sizeof(char) * (ft_strlen(buffer) - i + 1));
	if (!line)
		return (NULL);
	i++;
	while (buffer[i])
	{
		line[j++] = buffer[i];
		i++;
	}
	line[j] = '\0';
	free(buffer);
	return (line);
}

char	*ft_next_line(char *buffer)
{
	char	*line;
	int		i;

	i = 0;
	if (!buffer)
		return (NULL);
	while (buffer[i] && buffer[i] != '\n')
		i++;
	line = (char *)malloc(sizeof(char) * (i + 2));
	if (!line)
		return (NULL);
	i = 0;
	while (buffer[i] && buffer[i] != '\n')
	{
		line[i] = buffer[i];
		i++;
	}
	if (buffer[i] && buffer[i] == '\n')
	{
		line[i] = '\n';
		i++;
	}
	line[i] = '\0';
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*buffer;
	char		*next_line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = read_file(fd, buffer);
	if (!buffer)
		return (NULL);
	next_line = ft_next_line(buffer);
	buffer = ft_save_line(buffer);
	return (next_line);
}

#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int main()
{
	int fd;
	char *l;  

	fd = open("sample.txt", O_RDONLY);
	if (fd < 0)
	{
		perror("Failed to open file");
		return (1);
	}
	while ((l = get_next_line(fd)))
	{
		printf("%s", l);
		fflush(stdout);
		free(l);
	}
	close(fd);
	return (0);
}