/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akamamji <akamamji@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/07 21:56:30 by akamamji          #+#    #+#             */
/*   Updated: 2026/01/12 19:31:34 by akamamji         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	check_line(char *buffer, int end)
{
	int	i;

	if (!buffer)
		return (-1);
	i = 0;
	while (i < end)
	{
		if (buffer[i] == '\n')
			return (i);
		i++;
	}
	return (-1);
}

int	ft_strlen(char *s)
{
	int	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i])
		i++;
	return (i);
}

void	mem_cpy(char *dest, char *src, int len)
{
	int	i;

	if (!src || !dest)
		return ;
	i = 0;
	while (i < len)
	{
		dest[i] = src[i];
		i++;
	}
}

int	calc_remainder(char **remainder, int new_line_idx, int end)
{
	char	*new_remainder;
	int		new_len;

	if (!(*remainder))
		return (-1);
	if (new_line_idx < 0)
		new_line_idx = end;
	new_len = end - (new_line_idx + 1);
	if (new_len <= 0)
	{
		free(*remainder);
		*remainder = NULL;
		return (1);
	}
	new_remainder = malloc(new_len + 1);
	if (!new_remainder)
		return (-1);
	mem_cpy(new_remainder, *remainder + new_line_idx + 1, new_len);
	new_remainder[new_len] = '\0';
	free(*remainder);
	*remainder = new_remainder;
	return (1);
}

void	fill_line(char **line, char *remainder, int new_line_idx, int end)
{
	int	len;

	if (new_line_idx >= 0)
		len = new_line_idx + 1;
	else
		len = end;
	*line = malloc(len + 1);
	if (!*line)
		return ;
	mem_cpy(*line, remainder, len);
	(*line)[len] = '\0';
}
