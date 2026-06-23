/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcrespo- <jcrespo-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/01 14:43:21 by jcrespo-          #+#    #+#             */
/*   Updated: 2025/12/04 15:16:49 by jcrespo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*join_free(char *source, const char *additive, int copylength)
{
	int		sourcelength;
	char	*output;

	sourcelength = 0;
	if (source != NULL)
		sourcelength = ft_strlen(source);
	output = malloc(sourcelength + copylength + 1);
	if (!output)
		return (NULL);
	if (source)
	{
		ft_memmove(output, source, sourcelength);
		free(source);
	}
	ft_memmove(output + sourcelength, additive, copylength);
	output[sourcelength + copylength] = '\0';
	return (output);
}

static void	shift_buffer(char *buffer)
{
	int	copyfromoffset;
	int	remainingspace;

	copyfromoffset = 0;
	while (buffer[copyfromoffset] && buffer[copyfromoffset] != '\n')
		copyfromoffset++;
	if (buffer[copyfromoffset] == '\n')
		copyfromoffset++;
	remainingspace = BUFFER_SIZE - copyfromoffset;
	ft_memmove(buffer, buffer + copyfromoffset, remainingspace);
	ft_memset(buffer + remainingspace, '\0', copyfromoffset);
}

static int	fill_buffer(int fd, char *buffer)
{
	int	bytesread;

	if (buffer[0] != '\0')
		return (1);
	bytesread = read(fd, buffer, BUFFER_SIZE);
	if (bytesread <= 0)
		return (bytesread);
	buffer[bytesread] = '\0';
	return (bytesread);
}

static int	retrieve_chunk(char **output, char *buffer)
{
	int	chunk_len;

	chunk_len = length_until_newline(buffer);
	*output = join_free(*output, buffer, chunk_len);
	if (has_newline(buffer))
	{
		shift_buffer(buffer);
		return (1);
	}
	buffer[0] = '\0';
	return (0);
}

char	*get_next_line(int fd)
{
	static char	buffer[OPEN_MAX][BUFFER_SIZE + 1];
	char		*output;
	int			bytes_read;
	int			newline_found;

	if (fd < 0 || fd > OPEN_MAX || BUFFER_SIZE <= 0)
		return (NULL);
	output = NULL;
	bytes_read = 1;
	while (bytes_read > 0)
	{
		bytes_read = fill_buffer(fd, buffer[fd]);
		if (bytes_read <= 0)
			break ;
		newline_found = retrieve_chunk(&output, buffer[fd]);
		if (newline_found)
			break ;
	}
	return (output);
}
