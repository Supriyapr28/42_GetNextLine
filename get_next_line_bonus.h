/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spaipur- <spaipur-@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 14:53:19 by spaipur-          #+#    #+#             */
/*   Updated: 2025/08/05 14:53:21 by spaipur-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 10
# endif

# include <unistd.h>
# include <stdlib.h>

typedef struct s_join
{
	int	last_len;	/* known len of s1 */
	int	read_len;	/* known len of s2 */
	int	nl_idx;		/* first '\n' position, or -1 */
	int	full_len;	/* total length after join */
}	t_join;

char	*get_next_line(int fd);
char	*free_n_ret_null(char **p1, char **p2, char **p3);
char	*ft_str_join(char *s1, char *s2, t_join *j);
void	*ft_memcpy(void *dst, const void *src, size_t n);
void	get_len_n_nl_idx(char *last_buf, int *len, int *nl_idx);

#endif