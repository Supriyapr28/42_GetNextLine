/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spaipur- <spaipur-@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/27 11:00:44 by spaipur-          #+#    #+#             */
/*   Updated: 2025/07/31 19:23:16 by spaipur-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t ft_strlen(const char *s)
{
	size_t len;
	
	len = 0;
	while(*s++)
		len++;
	return (len);
}

char *ft_strjoin(char *s1,const char *s2)
{
	char *str;
	char *ptr;
	
	if(!s1 || !s2)
		return (NULL);
	str = (char *)malloc(sizeof(char) * (ft_strlen(s1) + ft_strlen(s2) + 1));
	if (!str)
		return (NULL);
	ptr = str;
	while(*s1)
		*ptr = *s1;
		ptr++;
		s1++;
	while(*s2)
		*ptr = *s2;
		ptr++;
		s2++;
	*ptr++ = '\0';
	return (str);
}

char	*ft_strchr(const char *s, int c)
{
	unsigned char	ch;

	ch = (unsigned char)c;
	while (*s)
	{
		if ((unsigned char) *s == ch)
			return ((char *)s);
		s++;
	}
	if (ch == '\0')
		return ((char *)s);
	return (NULL);
}

char *read_file(int fd, char *buffer)
{
	char *new_buffer;
	int no_of_bytes;
	char *temp;
	
	no_of_bytes = 1;
	new_buffer = (char *)malloc(sizeof(char) * BUFFER_SIZE + 1);
	if (!new_buffer)
		return (NULL);
	while (no_of_bytes > 0)
	{
		no_of_bytes = read(fd, new_buffer, BUFFER_SIZE);
		if (no_of_bytes == -1)
		{
			free(new_buffer);
			return (NULL);
		}
		new_buffer[no_of_bytes] = '\0';
		temp = ft_strjoin(buffer, new_buffer);
		if (temp && buffer) 
		{
			free(buffer);
			buffer = temp;
		}
		if (ft_strchr(buffer, '\n'))
			break;
	}
	free(new_buffer);
	return (buffer);
}
char *ft_save_line(char *buffer)
{
	char *line;
	int i;
	int j;

	i = 0;
	j = 0;
	if (!buffer[i])
		return (NULL);
	while (buffer[i] && buffer[i] != '\n') 
		i++;
	line = (char *)malloc(sizeof(char) * (sizeof(buffer) - i + 1));
	if (!line)
		return (NULL);
	i++;
	while(buffer[i])
	{
		line[j] = buffer[i];
		i++;
		j++;
	}
	free(buffer);
	return (line);
}
char *ft_next_line(char *buffer)
{
	char *line;
	int i;

	i = 0;
	if (!buffer[i])
		return (NULL);
	while (buffer[i] && buffer[i] != '\n')
		i++;
	line = (char *)malloc(sizeof(char) * i + 2);
	if (!line)
		return (NULL);
	i = 0;
	while (buffer[i] && buffer[i] != '\n')
	{
		line[i] = buffer[i];
		i++;
	}
	if (buffer[i] == '\n')
	{
		line[i] = buffer[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

char *get_next_line(int fd)
{
	char *buffer;
	int	no_of_bytes;
	char *next_line;
	static int offset = 0;

	buffer = (char *)malloc(sizeof(char) * BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	read_file(fd, offset, buffer);
	next_line = ft_next_line(buffer);
	buffer = ft_save_line(buffer);
	return (next_line);
}

#include<fcntl.h>
#include<stdio.h>
int main()
{
	int fd;
	char *line;
	char *str;
	FILE *fptr;   

	fd = open("sample.txt", O_RDONLY);
	line = get_next_line(fd);
	printf("%s\n",line);
	close(fd);
	return (0);
}
