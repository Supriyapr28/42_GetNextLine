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

char	*extract_line(char **src, int nl_idx, char **left_over,
		int left_over_len)
{
	char	*line;
	char	*temp;

	line = (char *)malloc(sizeof(char) * (nl_idx + 2));
	if (!line)
		return (free_n_ret_null(src, left_over, NULL));
	if (nl_idx >= 1)
		ft_memcpy(line, *src, nl_idx);
	line[nl_idx] = '\n';
	line[nl_idx + 1] = '\0';
	if (left_over_len > 0)
	{
		temp = malloc(sizeof(char) * (left_over_len + 1));
		if (!temp)
			return (free_n_ret_null(&line, src, left_over));
		ft_memcpy(temp, &((*src)[nl_idx + 1]), left_over_len);
		temp[left_over_len] = '\0';
		*left_over = free_n_ret_null(left_over, src, NULL);
		*left_over = temp;
		return (line);
	}
	*left_over = free_n_ret_null(src, left_over, NULL);
	return (line);
}

static char	*handle_eof(char **left_over, int len, char *cur_buf)
{
	char	*line;
	int		nl_idx;
	int		left_over_len;

	free(cur_buf);
	nl_idx = 0;
	while (*left_over && (*left_over)[nl_idx])
	{
		if ((*left_over)[nl_idx] == '\n')
		{
			left_over_len = len - nl_idx - 1;
			return (extract_line(left_over, nl_idx, left_over, left_over_len));
		}
		nl_idx++;
	}
	line = *left_over;
	*left_over = NULL;
	return (line);
}

static int	handle_new_data(char **left_over, char *curr_buffer,
	char **line, t_join *j)
{
	char	*full_str;
	int		left_over_len;

	curr_buffer[j->read_len] = '\0';
	j->nl_idx = -1;
	full_str = ft_str_join(*left_over, curr_buffer, j);
	if (!full_str)
	{
		*line = free_n_ret_null(left_over, &curr_buffer, NULL);
		return (0);
	}
	*left_over = free_n_ret_null(left_over, NULL, NULL);
	if (j->nl_idx != -1)
	{
		free(curr_buffer);
		left_over_len = j->full_len - j->nl_idx - 1;
		*line = extract_line(&full_str, j->nl_idx, left_over, left_over_len);
		return (0);
	}
	*left_over = full_str;
	return (1);
}

static char	*process_data_from_file(int fd, char **last_read, int last_len)
{
	char	*curr_buffer;
	char	*line;
	t_join	j;

	curr_buffer = (char *)malloc(sizeof(char) * (BUFFER_SIZE + 1));
	j.last_len = last_len;
	if (!curr_buffer)
		return (free_n_ret_null(last_read, NULL, NULL));
	while (1)
	{
		j.read_len = read(fd, curr_buffer, BUFFER_SIZE);
		if (j.read_len < 0)
			return (free_n_ret_null(last_read, &curr_buffer, NULL));
		else if (j.read_len == 0)
			return (handle_eof(last_read, j.last_len, curr_buffer));
		if (handle_new_data(last_read, curr_buffer, &line, &j) == 0)
			return (line);
		j.last_len = j.full_len;
	}
}

char	*get_next_line(int fd)
{
	static char	*last_buf[1024];
	int			nl_idx;
	char		*tmp;
	int			len;
	int			left_over_len;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	tmp = last_buf[fd];
	nl_idx = 0;
	len = 0;
	if (tmp)
		while (*tmp++)
			len++;
	while (last_buf[fd] && last_buf[fd][nl_idx])
	{
		if (last_buf[fd][nl_idx] == '\n')
		{
			left_over_len = len - nl_idx - 1;
			return (extract_line(&(last_buf[fd]), nl_idx,
					&(last_buf[fd]), left_over_len));
		}
		nl_idx++;
	}
	return (process_data_from_file(fd, &(last_buf[fd]), len));
}
