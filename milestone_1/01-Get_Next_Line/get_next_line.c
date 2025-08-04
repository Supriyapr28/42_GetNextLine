/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spaipur- <spaipur-@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/27 11:00:44 by spaipur-          #+#    #+#             */
/*   Updated: 2025/08/04 22:08:13 by spaipur-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	ft_bzero(void *s, size_t n)
{
	size_t			i;
	unsigned char	*str;

	i = 0;
	str = (unsigned char *)s;
	while (i < n)
	{
		str[i] = '\0';
		i++;
	}
}

void	*ft_calloc(size_t count, size_t size)
{
	char	*s;

	s = malloc(count * size);
	if (!s)
		return (NULL);
	ft_bzero(s, count * size);
	return (s);
}

size_t ft_strlen(const char *s)
{
	size_t len;
	
	len = 0;
	if (!s)
		return len;
	while(*s++)
		len++;
	return (len);
}

char *ft_strjoin(char *s1,const char *s2)
{
	char *str;
	int i;
	int j;
	int len;
	
	
	len = (ft_strlen(s1) + ft_strlen(s2) + 1);
	str = (char *)malloc(sizeof(char) * len);
	if (!str)
		return (NULL);
	i = 0;
	if(s1) {
		while(s1[i])
		{
			str[i] = s1[i];
			i++;
		}
	}
	j = 0;
	if(s2) {
		while(s2[j])
		{
			str[i] = s2[j];
			i++;
			j++;
		}
	}
	str[i] = '\0';
	return (str);
}

char	*ft_strchr(const char *s, int findchar)
{
	char *str;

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

char *ft_join_n_free(char *buffer, char *new_buf)
{
	char *temp_buf;
	
	temp_buf = ft_strjoin(buffer, new_buf);
	if(buffer)
		free(buffer);
	return (temp_buf);
}

char *read_file(int fd, char *buffer)
{
	char *temp_buf;
	int bytes_read;
	
	temp_buf = (char *)malloc(sizeof(char) * BUFFER_SIZE + 1);
	if (!temp_buf)
		return (NULL);
	bytes_read = 1;
	while (bytes_read > 0)
	{
		bytes_read = read(fd, temp_buf, BUFFER_SIZE);
		if (bytes_read == -1)
		{
			free(temp_buf);
			return (NULL);
		}
		temp_buf[bytes_read] = '\0';
		buffer = ft_join_n_free(buffer, temp_buf);
		if (ft_strchr(buffer, '\n'))
			break;
		if (bytes_read == 0) {
			if(ft_strlen(buffer) == 0) {
				free(buffer);
				return (NULL);	
			}
			break;
		}
	}
	free(temp_buf);
	return (buffer);
}

char *ft_save_line(char *buffer)
{
	char *line;
	int i;
	int j;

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
	while(buffer[i])
	{
		line[j++] = buffer[i];
		i++;
	}
	line[j] = '\0';
	free(buffer);
	return (line);
}

char *ft_next_line(char *buffer)
{
	char *line;
	int i;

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

char *get_next_line(int fd)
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

#include<fcntl.h>
#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>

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
