/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spaipur- <spaipur-@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/27 11:16:41 by spaipur-          #+#    #+#             */
/*   Updated: 2025/07/30 19:12:38 by spaipur-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
#define GET_NEXT_LINE_H

#define BUFFER_SIZE 30

#include <unistd.h>
#include <stdlib.h>

char *get_next_line(int fd);
char *ft_next_line(char *buffer);
char *ft_strjoin(char *s1,const char *s2);

#endif