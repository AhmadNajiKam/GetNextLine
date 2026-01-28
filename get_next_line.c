/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akamamji <akamamji@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/07 20:17:12 by akamamji          #+#    #+#             */
/*   Updated: 2026/01/14 13:05:36 by akamamji         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line.h"
#include <stdlib.h>

static int	resize_remainder(char **remainder, char *buffer, int end, int count)
{
	char	*new_remainder;

	if (count <= 0)
		return (0);
	new_remainder = malloc(end + count + 1);
	if (!new_remainder)
		return (-1);
	if (*remainder)
	{
		mem_cpy(new_remainder, *remainder, end);
		free(*remainder);
	}
	mem_cpy(new_remainder + end, buffer, count);
	new_remainder[end + count] = '\0';
	*remainder = new_remainder;
	return (0);
}

static void	init_state(char *remainder, int *end, int *new_line_idx)
{
	if (remainder)
	{
		*end = ft_strlen(remainder);
		*new_line_idx = check_line(remainder, *end);
	}
	else
	{
		*end = 0;
		*new_line_idx = -1;
	}
}

static int	read_until_nl(int fd, char **remainder, int *end, int *nl_idx)
{
	char	*buf;
	int		count;

	if (BUFFER_SIZE < 0)
		return (-1);
	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (-1);
	count = 1;
	while (*nl_idx == -1 && count > 0)
	{
		count = read(fd, buf, BUFFER_SIZE);
		if (count > 0)
		{
			if (resize_remainder(remainder, buf, *end, count) == -1)
				count = -1;
			else
			{
				*end += count;
				*nl_idx = check_line(*remainder, *end);
			}
		}
	}
	free(buf);
	return (count);
}

static void	reader(int fd, char **remainder, char **line)
{
	int	end;
	int	new_line_idx;

	init_state(*remainder, &end, &new_line_idx);
	if (read_until_nl(fd, remainder, &end, &new_line_idx) < 0)
	{
		free(*remainder);
		*remainder = NULL;
		*line = NULL;
		return ;
	}
	if (!*remainder || end == 0)
	{
		*line = NULL;
		return ;
	}
	fill_line(line, *remainder, new_line_idx, end);
	calc_remainder(remainder, new_line_idx, end);
}

char	*get_next_line(int fd)
{
	static char	*remainder;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	line = NULL;
	reader(fd, &remainder, &line);
	return (line);
}
