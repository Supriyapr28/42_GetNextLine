/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: spaipur- <spaipur-@student.42heilbronn.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 12:03:55 by spaipur-          #+#    #+#             */
/*   Updated: 2025/08/05 16:00:01 by spaipur-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


// #include <fcntl.h>
// #include <stdio.h>
// #include "get_next_line.h"

// int main()
// {
// 	int fd;
// 	char *l;  

// 	fd = open("sample.txt", O_RDONLY);
// 	if (fd < 0)
// 	{
// 		perror("Failed to open file");
// 		return (1);
// 	}
// 	while ((l = get_next_line(fd)))
// 	{
// 		printf("%s", l);
// 		fflush(stdout);
// 		free(l);
// 	}
// 	close(fd);
// 	return (0);
// }