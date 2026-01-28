/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: akamamji <akamamji@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/07 20:11:53 by akamamji          #+#    #+#             */
/*   Updated: 2026/01/12 19:31:30 by akamamji         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1024
# endif
# include <stddef.h>
# include <stdlib.h>
# include <unistd.h>

char	*get_next_line(int fd);
int		check_line(char *buffer, int end);
int		ft_strlen(char *s);
void	mem_cpy(char *dest, char *src, int len);
int		calc_remainder(char **remainder, int new_line_idx, int end);
void	fill_line(char **line, char *remainder, int new_line_idx, int end);
#endif
