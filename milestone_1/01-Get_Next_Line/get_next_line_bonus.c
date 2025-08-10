/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spaipur- <spaipur-@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 14:51:18 by spaipur-          #+#    #+#             */
/*   Updated: 2025/08/05 15:56:58 by spaipur-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_line_n_update_lastread(char *src, int len,
	int nl_index, char **left_over)
{
	char	*line;
	int		left_over_len;

	line = (char *)malloc(sizeof(char) * (nl_index + 2));
	if (!line)
		return (free_n_ret_null(left_over, NULL));
	if (nl_index >= 1)
		ft_memcpy(line, src, nl_index);
	line[nl_index] = '\n';
	line[nl_index + 1] = '\0';
	left_over_len = len - nl_index - 1;
	if (left_over_len > 0)
	{
		*left_over = malloc(sizeof(char) * (left_over_len + 1));
		if (!*left_over)
			return (free_n_ret_null(&line, NULL));
		ft_memcpy(*left_over, &src[nl_index + 1], left_over_len);
		(*left_over)[left_over_len] = '\0';
		return (line);
	}
	*left_over = NULL;
	return (line);
}

static char	*handle_eof(char **left_over, int left_over_length)
{
	char	*next_line;
	int		index;
	char	*tmp;

	index = 0;
	while ((*left_over)[index])
	{
		if ((*left_over)[index] == '\n')
		{
			next_line = get_line_n_update_lastread(*left_over,
					ft_strlen(*left_over), index, &tmp);
			*left_over = free_n_ret_null(left_over, NULL);
			*left_over = tmp;
			return (next_line);
		}
		index++;
	}
	next_line = (char *)malloc(sizeof(char) * (left_over_length + 1));
	if (!next_line)
		return (free_n_ret_null(left_over, NULL));
	if (left_over_length > 0)
		ft_memcpy(next_line, *left_over, left_over_length);
	next_line[left_over_length] = '\0';
	*left_over = free_n_ret_null(left_over, NULL);
	return (next_line);
}

static int	handle_new_data(char **left_over, char *curr_buffer,
	char **result, int read_len)
{
	char	*full_str;
	int		index;
	int		full_len;

	curr_buffer[read_len] = '\0';
	index = -1;
	full_str = ft_str_join(*left_over, curr_buffer, &index, &full_len);
	if (!full_str)
	{
		*result = free_n_ret_null(left_over, &curr_buffer);
		return (0);
	}
	*left_over = free_n_ret_null(left_over, NULL);
	if (index != -1)
	{
		free(curr_buffer);
		*result = get_line_n_update_lastread(full_str,
				full_len, index, left_over);
		free(full_str);
		return (0);
	}
	*left_over = full_str;
	return (1);
}

static char	*process_data_from_file(int fd, char **last_read)
{
	char	*curr_buffer;
	int		read_len;
	char	*result;

	curr_buffer = (char *)malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!curr_buffer)
		return (free_n_ret_null(last_read, NULL));
	while (1)
	{
		read_len = read(fd, curr_buffer, BUFFER_SIZE);
		if (read_len < 0)
			return (free_n_ret_null(last_read, &curr_buffer));
		else if (read_len == 0)
		{
			free(curr_buffer);
			if (*last_read)
				return (handle_eof(last_read, ft_strlen(*last_read)));
			return (NULL);
		}
		else
			if (handle_new_data(last_read, curr_buffer, &result, read_len) == 0)
				return (result);
	}
}

char	*get_next_line(int fd)
{
	static char	*last_read[1024];
	int			nl_idx;
	char		*tmp;
	char		*next_line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	tmp = NULL;
	nl_idx = 0;
	if (last_read[fd])
	{
		while (last_read[fd][nl_idx])
		{
			if (last_read[fd][nl_idx] == '\n')
			{
				next_line = get_line_n_update_lastread(last_read[fd],
						ft_strlen(last_read[fd]), nl_idx, &tmp);
				last_read[fd] = free_n_ret_null(&(last_read[fd]), NULL);
				last_read[fd] = tmp;
				return (next_line);
			}
			nl_idx++;
		}
	}
	return (process_data_from_file(fd, &(last_read[fd])));
}
